#include "btree.h"
#include "bnode.h"
#include "bnode_inner.h"
#include "bnode_leaf.h"

#include <cassert>

using namespace std;

const int LEAF_ORDER = BTREE_LEAF_SIZE/2;
const int INNER_ORDER = (BTREE_FANOUT-1)/2;

Btree::Btree() : root(new Bnode_leaf), size(0) {
    // Fill in here if needed
}

Btree::~Btree() {
    // Don't forget to deallocate memory
}

bool Btree::insert(VALUETYPE value) {
    // TODO: Implement this
}

static VALUETYPE subtree_min(Bnode* node) {
    Bnode_inner* inner;

    while ((inner = dynamic_cast<Bnode_inner*>(node))) {
        node = inner->getChild(0);
    }

    Bnode_leaf* leaf = dynamic_cast<Bnode_leaf*>(node);

    return leaf->get(0);
}

static void update_min(Bnode* node) {
    VALUETYPE value = subtree_min(node);

    while (node->parent != nullptr) {
        Bnode_inner* parent = node->parent;

        int idx = parent->find_child(node);

        if (idx > 0) {
            parent->replace_value(value, idx - 1);
            return;
        }

        node = parent;
    }
}


bool Btree::remove(VALUETYPE value) {
    // TODO: Implement this
    Bnode* current = root;
    Bnode_inner* inner;

    while ((inner = dynamic_cast<Bnode_inner*>(current))) {
        int idx = inner->find_value_gt(value);
        current = inner->getChild(idx);
    }
    Bnode_leaf* leaf = dynamic_cast<Bnode_leaf*>(current);

    int remove_idx = -1;

    for (int i = 0; i < leaf->getNumValues(); ++i) {
        if (leaf->get(i) == value) {
            remove_idx = i;
            break;
        }
    }

    if (remove_idx == -1) {
        return false;
    }

    vector<Data*> remaining;

    for (int i = 0; i < leaf->getNumValues(); ++i) {
        if (i != remove_idx) {
            remaining.push_back(leaf->getData(i));
        }
    }

    delete leaf->getData(remove_idx);

    leaf->clear();

    for (Data* data : remaining) {
        leaf->insert(data);
    }

    size--;

    if (leaf == root) {
        return true;
    }

    if (leaf->getNumValues() >= LEAF_ORDER) {
        update_min(leaf);
        return true;
    }

    Bnode_leaf* right = leaf->next;
    Bnode_leaf* left = leaf->prev;

    if (right != nullptr &&
        right->getNumValues() > LEAF_ORDER) {

        leaf->redistribute(right);

        update_min(leaf);
        update_min(right);

        return true;
    }

    if (left != nullptr &&
        left->getNumValues() > LEAF_ORDER) {

        left->redistribute(leaf);

        update_min(left);
        update_min(leaf);

        return true;
    }


    Bnode_leaf* merge_left;
    Bnode_leaf* merge_right;

    if (right != nullptr) {
        merge_left = leaf;
        merge_right = right;
    }
    else {
        merge_left = left;
        merge_right = leaf;
    }

    Bnode_inner* parent = merge_right->parent;
    int child_idx = parent->find_child(merge_right);

    for (int i = 0; i < merge_right->getNumValues(); ++i) {
        merge_left->insert(merge_right->getData(i));
    }

    merge_right->clear();


    merge_left->next = merge_right->next;

    if (merge_right->next != nullptr) {
        merge_right->next->prev = merge_left;
    }

    merge_right->next = nullptr;
    merge_right->prev = nullptr;

    parent->remove_child(child_idx);

    if (child_idx > 0) {
        parent->remove_value(child_idx - 1);
    }
    else {
        parent->remove_value(0);
    }

    delete merge_right;

    update_min(merge_left);

    if (parent->getNumChildren() > 0) {
        update_min(parent);
    }

    Bnode_inner* node = parent;

    while (node != nullptr) {

        if (node == root) {
            if (node->getNumValues() == 0) {
                root = node->getChild(0);
                root->parent = nullptr;

                node->clear();
                delete node;
            }

            break;
        }

        if (node->getNumValues() >= INNER_ORDER) {
            break;
        }

        Bnode_inner* p = node->parent;
        int idx = p->find_child(node);

        Bnode_inner* right_inner = nullptr;
        Bnode_inner* left_inner = nullptr;

        if (idx + 1 < p->getNumChildren()) {
            right_inner = dynamic_cast<Bnode_inner*>(
                p->getChild(idx + 1)
            );
        }

        if (idx > 0) {
            left_inner = dynamic_cast<Bnode_inner*>(
                p->getChild(idx - 1)
            );
        }

        if (right_inner != nullptr &&
            right_inner->getNumValues() > INNER_ORDER) {

            VALUETYPE separator =
                node->redistribute(right_inner, idx);

            p->replace_value(separator, idx);

            break;
        }

        if (left_inner != nullptr &&
            left_inner->getNumValues() > INNER_ORDER) {

            VALUETYPE separator =
                left_inner->redistribute(node, idx - 1);

            p->replace_value(separator, idx - 1);

            break;
        }

        if (right_inner != nullptr) {
            node->merge(right_inner, idx);

            p->remove_value(idx);
            p->remove_child(idx + 1);

            delete right_inner;
        }

        else if (left_inner != nullptr) {
            left_inner->merge(node, idx - 1);

            p->remove_value(idx - 1);
            p->remove_child(idx);

            delete node;
        }

        node = p;
    }

    return true;

}

vector<Data*> Btree::search_range(VALUETYPE begin, VALUETYPE end) {
    // TODO: Implement this
}

//
// Given code
//
Data* Btree::search(VALUETYPE value) {
    assert(root);
    Bnode* current = root;

    // Have not reached a leaf node yet
    Bnode_inner* inner;
    // A dynamic cast <T> will return a nullptr if the given input is polymorphically a T
    //                    will return a upcasted pointer to a T* if given input is polymorphically a T
    while (inner = dynamic_cast<Bnode_inner*>(current)) {
        int find_index = inner->find_value_gt(value);
        current = inner->getChild(find_index);
    }

    // Found a leaf node
    Bnode_leaf* leaf = dynamic_cast<Bnode_leaf*>(current);
    assert(leaf);
    for (int i = 0; i < leaf->getNumValues(); ++i) {
        if (leaf->get(i) > value)    return nullptr; // passed the possible location
        if (leaf->get(i) == value)   return leaf->getData(i);
    }

    // reached past the possible values - not here
    return nullptr;
}

