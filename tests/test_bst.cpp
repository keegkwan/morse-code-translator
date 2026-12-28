#include "BST.hpp"
#include <cassert>
int main() {
    BST<char,string> tree;
    assert(tree.search('S') == "...");
    assert(tree.search('O') == "---");
    assert(tree.search('@').empty());
    tree.destroyTree(); assert(tree.isEmpty());
}
