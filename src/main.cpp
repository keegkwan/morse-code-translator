#include "BST.hpp"

int main()
{
    BST<char, string> tree;  //builds the tree

    cout << "In-Order Traversal:\n";
    tree.inOrderTraversal(); // Print the tree

    
    printFileContents(); //print convert.txt
    convertTextToMorse(tree);//print morse translation
    return 0;
}

