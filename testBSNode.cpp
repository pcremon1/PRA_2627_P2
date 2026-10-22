#include <cassert>
#include <iostream>
#include "BSNode.h"
int main() {
    BSNode<int> left(1), right(3), root(2, &left, &right);
    assert(root.left->elem == 1 && root.right->elem == 3);
    std::cout << root << " " << left << " " << right << '\n';
}
