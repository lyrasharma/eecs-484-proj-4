#include "bnode_leaf.h"
#include <vector> 

using namespace std;

Bnode_leaf::~Bnode_leaf() {
    for (int i = 0; i < num_values; ++i) {
        delete values[i];
    }

    if(prev) {
        prev->next = next;
    }
    if(next) {
        next->prev = prev;
    }

}

VALUETYPE Bnode_leaf::merge(Bnode_leaf* rhs) {
    assert(num_values + rhs->getNumValues() < BTREE_LEAF_SIZE);
    assert(rhs->num_values > 0);
    VALUETYPE retVal = rhs->get(0);

    Bnode_leaf* save = next;
    next = next->next;
    if (next) next->prev = this;

    for (int i = 0; i < rhs->getNumValues(); ++i)
        insert(rhs->getData(i));

    rhs->clear();
    return retVal;
}

VALUETYPE Bnode_leaf::redistribute(Bnode_leaf* rhs) {
    // TODO: Implement this
    vector<Data*> all_values;

    for (int i = 0; i < num_values; ++i) {
        all_values.push_back(values[i]);
    }

    for(int i = 0; i < rhs->num_values; ++i) {
        all_values.push_back(rhs->values[i]);
    }

    clear();
    rhs->clear();

    int midpoint = all_values.size() / 2;

    for(int i = 0; i < midpoint; ++i) {
        insert(all_values[i]);
    }

    for (int i = midpoint; i < (int)all_values.size(); ++i) {
        rhs->insert(all_values[i]);
    }

    return rhs->get(0);
}

Bnode_leaf* Bnode_leaf::split(VALUETYPE insert_value) {
    assert(num_values == BTREE_LEAF_SIZE);
    
    Bnode_leaf* right = new Bnode_leaf;
    for(int i = BTREE_LEAF_SIZE / 2; i < BTREE_LEAF_SIZE; ++i) {
        right->insert(values[i]);
    }
    num_values = BTREE_LEAF_SIZE / 2;

    if (insert_value < right->get(0)) {
        insert(insert_value);
    }
    else {
        right->insert(insert_value);
    }

    right->next = next;
    if (next) {
        next->prev = right;
    }
    next = right;
    right->prev = this;

    right->parent = parent;
    return right;
}


