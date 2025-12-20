#ifndef BST_H
#define BST_H

#include <cstddef>

class BST {
private:
    struct Node {
        int data;
        unsigned int count;
        Node* left;
        Node* right;

        Node(int value);
    };

    Node* root;
    size_t size;

    void destroyTree(Node* node);

public:
    BST();
    ~BST();

    void insert(int value);
    bool find(int value, unsigned int& comparisons) const;
    void remove(int value);

    size_t getSize() const;
    bool empty() const;
    void clear();
};

#endif