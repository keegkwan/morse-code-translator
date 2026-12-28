#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using std::cin;
using std::cout;
using std::endl;
using std::ifstream;
using std::string;

template <typename KEY, typename VALUE>
class BST
{
private:
    //yes I put the node inside the BST class and no I dont regret it
    class Node
    {
    public:
        Node(KEY newKey, VALUE newValue)
            : key(newKey), value(newValue), mpLeft(nullptr), mpRight(nullptr) {}

        KEY getKey() const { return key; }
        VALUE getValue() const { return value; }

        Node* getLeftPtr() const { return mpLeft; }
        Node* getRightPtr() const { return mpRight; }

        void setLeftPtr(Node* newLeftPtr) { mpLeft = newLeftPtr; }
        void setRightPtr(Node* newRightPtr) { mpRight = newRightPtr; }

    private:
        KEY key; // key is the character value
        VALUE value; // value is the morse string for the character
        Node* mpLeft;//silly pointers
        Node* mpRight;
    };

public:
    BST();  // Constructor
    ~BST(); // destructor
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    //functions
    void inOrderTraversal() const;
    bool isEmpty() const;
    void destroyTree();
    void insert(KEY newKey, VALUE newValue);
    VALUE search(KEY newKey) const;

private:
    //dang thats a lot of private functions
    VALUE search(KEY newKey, Node* pTree) const;
    void insert(KEY newKey, VALUE newValue, Node* pTree);
    void inOrderTraversal(Node* pTree) const;
    void destroyTree(Node* pTree);

    Node* mpRoot;
};

// Constructor
template <typename KEY, typename VALUE>
BST<KEY, VALUE>::BST() : mpRoot(nullptr)
{
    ifstream inFile("MorseTable.txt"); // Open the file directly

    if (!inFile)
    {
        cout << "Unable to open file" << endl;
        return;
    }

    KEY key;
    VALUE value;

    while (inFile >> key) // Read key
    {
        inFile.ignore(); // this is for ignoring whitespace but you already know that
        std::getline(inFile, value); // Read the string

        insert(key, value); // Inserting into the tree
    }

    inFile.close(); 
}

// Destructor
template <typename KEY, typename VALUE>
BST<KEY, VALUE>::~BST()
{
    destroyTree(mpRoot);
}

// Insert function (public)
template <typename KEY, typename VALUE>
void BST<KEY, VALUE>::insert(KEY newKey, VALUE newValue)
{
    insert(newKey, newValue, mpRoot);
}
// Insert but its private this time
template <typename KEY, typename VALUE>
void BST<KEY, VALUE>::insert(KEY newKey, VALUE newValue, Node* pTree)
{//very similar to andy's insert function but with my template
    if (pTree == nullptr)//tree is empty
    {
        mpRoot = new Node(newKey, newValue);
    }
    else
    {
        if (newKey < pTree->getKey()) // Insert into left subtree
        {
            if (pTree->getLeftPtr() == nullptr)
            {
                pTree->setLeftPtr(new Node(newKey, newValue));
            }
            else
            {
                insert(newKey, newValue, pTree->getLeftPtr());
            }
        }
        else if (newKey > pTree->getKey()) // Insert into right subtree
        {
            if (pTree->getRightPtr() == nullptr)
            {
                pTree->setRightPtr(new Node(newKey, newValue));
            }
            else
            {
                insert(newKey, newValue, pTree->getRightPtr());
            }
        }
        else // Duplicate keys are ignored
        {
            cout << "Duplicate key: " << newKey << " is not allowed." << endl;
        }
    }
}

// In-order traversal print
template <typename KEY, typename VALUE>
void BST<KEY, VALUE>::inOrderTraversal() const
{
    inOrderTraversal(mpRoot);
}

template <typename KEY, typename VALUE>
void BST<KEY, VALUE>::inOrderTraversal(Node* pTree) const
{
    if (pTree != nullptr)
    {
        inOrderTraversal(pTree->getLeftPtr()); // Left
        cout << pTree->getKey() << " -> " << pTree->getValue() << endl; // Print node
        inOrderTraversal(pTree->getRightPtr()); // Right
    }
}

// Check if the tree is empty
template <typename KEY, typename VALUE>
bool BST<KEY, VALUE>::isEmpty() const
{
    return mpRoot == nullptr;
}

// Destroy the tree
template <typename KEY, typename VALUE>
void BST<KEY, VALUE>::destroyTree(Node* pTree)
{
    if (pTree != nullptr)
    {
        destroyTree(pTree->getLeftPtr());
        destroyTree(pTree->getRightPtr());
        delete pTree;
    }
}

template <typename KEY, typename VALUE>
void BST<KEY, VALUE>::destroyTree()
{
    destroyTree(mpRoot);
    mpRoot = nullptr;
}

//search function
template<typename KEY, typename VALUE>
 VALUE BST<KEY, VALUE>::search(KEY newKey) const
{
    return search(newKey, mpRoot);
}

template <typename KEY, typename VALUE>
VALUE BST<KEY, VALUE>::search(KEY newKey, Node* pTree) const
{
    if (pTree == nullptr)// if tree is empty
    {
        cout << "search failed" << endl;
        return VALUE();
    }

    if (pTree->getKey() == newKey)// if the key is found
    {
        return pTree->getValue();
    }
    else if (pTree->getKey() > newKey) // key is less than the node go left
    {
        return search(newKey, pTree->getLeftPtr());
    }
    else if (pTree->getKey() < newKey)// key is more than the node go right
    {
        return search(newKey, pTree->getRightPtr());
    }
    return VALUE();
}



void convertTextToMorse(BST<char, string>& tree)
{
    ifstream inFile("Convert.txt");
    if (!inFile)// check we opened the file
    {
        cout << "Unable to open Convert.txt" << endl;
        return;
    }

    cout << "\nMorse Code Output:\n" << endl;

    char ch;
    while (inFile.get(ch)) // Read character using get
    {
        if (ch == '\n')
        {
            cout << endl; //check for newlines and keep them
        }
        else if (ch == ' ')
        {
            cout << "   "; // seperate words with spaces
        }
        else
        {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch))); // Convert lowercase to uppercase (I lowkey had to look up how to do this)
            string morseCode = tree.search(ch); // Search BST for morese code
            if (!morseCode.empty())
            {
                cout << morseCode << " "; // Separate characters with spaces
            }

        }
        
    }
    cout << endl;
    inFile.close();//closing the file like a champ
}


//this was just so I can display the convert.txt before doing the translation
void printFileContents()
{
    ifstream inFile("Convert.txt");
    if (!inFile)
    {
        cout << "Unable to open Convert.txt" << endl;
        return;
    }

    string line;
    while (getline(inFile, line)) // Read the file
    {
        cout << line << endl; // Print each line
    }

    inFile.close(); // Close the file again
}