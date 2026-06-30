#include <cassert>
#include <iostream>
#include "ListBST.hpp"


void test_insert_and_find() {
    ListBST<int, std::string> bst;

    assert(bst.empty());
    assert(bst.size() == 0);

    assert(bst.insert(5, "five"));
    assert(bst.insert(3, "three"));
    assert(bst.insert(7, "seven"));
    assert(!bst.insert(5, "duplicate"));  // should fail

    assert(bst.find(3));
    assert(bst.find(5));
    assert(!bst.find(10));
}

void test_get_and_update() {
    ListBST<int, std::string> bst;
    bst.insert(4, "four");
    bst.insert(2, "two");
    bst.insert(6, "six");

    assert(bst.get(4) == "four");
    assert(bst.get(6) == "six");

    bst.update(2, "TWO");
    assert(bst.get(2) == "TWO");

    try {
        bst.update(10, "ten");
        assert(false); // shouldn't reach here
    } catch (std::runtime_error&) {
        // expected
    }
}

void test_remove() {
    ListBST<int, std::string> bst;
    bst.insert(10, "ten");
    bst.insert(5, "five");
    bst.insert(15, "fifteen");
    bst.insert(12, "twelve");
    bst.insert(18, "eighteen");

    assert(bst.remove(5));     // leaf
    assert(!bst.find(5));

    assert(bst.remove(15));    // has children
    assert(!bst.find(15));
    assert(bst.find(12));
    assert(bst.find(18));

    assert(bst.remove(10));    // root
    assert(!bst.find(10));

    assert(!bst.remove(100));  // not found
}

void test_min_max_clear() {
    ListBST<int, int> bst;
    bst.insert(9, 9);
    bst.insert(3, 3);
    bst.insert(14, 14);
    bst.insert(1, 1);
    bst.insert(13, 13);

    assert(bst.find_min() == 1);
    assert(bst.find_max() == 14);

    bst.clear();
    assert(bst.empty());
    assert(bst.size() == 0);

    try {
        bst.find_min();
        assert(false);
    } catch (std::runtime_error&) {}

    try {
        bst.find_max();
        assert(false);
    } catch (std::runtime_error&) {}
}


int main() {
    std::cout << "Running unit tests for ListBST...\n";

    test_insert_and_find();
    test_get_and_update();
    test_remove();
    test_min_max_clear();

    std::cout << "All tests passed successfully.\n";
    return 0;
}
