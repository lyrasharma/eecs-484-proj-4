# enables c++11 on CAEN - TODO: check if this is still needed
PATH := /usr/um/gcc-4.7.0/bin:$(PATH)
LD_LIBRARY_PATH := /usr/um/gcc-4.7.0/lib64
LD_RUN_PATH := /usr/um/gcc-4.7.0/lib64

CXXFLAGS = -g3 -std=c++11

main: bnode_inner.o bnode_leaf.o bnode.o btree.o impl.o mainfile.cpp constants.h
	g++ $(CXXFLAGS) $^ -o main

bnode_inner.o: bnode_inner.h bnode_inner.cpp constants.h
	g++ -c $(CXXFLAGS) bnode_inner.cpp

bnode_leaf.o: bnode_leaf.h bnode_leaf.cpp constants.h
	g++ -c $(CXXFLAGS) bnode_leaf.cpp

bnode.o: bnode.h bnode.cpp constants.h
	g++ -c $(CXXFLAGS) bnode.cpp

btree.o: btree.h btree.cpp constants.h
	g++ -c $(CXXFLAGS) btree.cpp

impl.o: impl.cpp constants.h
	g++ -c $(CXXFLAGS) $^


clean:
	rm -f *.o *.gch main a.out

