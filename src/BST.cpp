#include "BST.h"
#include <cstddef>
#include <stdexcept>
#include <iostream>

BST::Node::Node(int value) : data(value), count(1), left(NULL), right(NULL) {}

void BST::destroyTree(Node* node) {
    while (node != NULL) {
        if (node->left != NULL) {
            Node* left = node->left;
            node->left = left->right;
            left->right = node;
            node = left;
        } else {
            Node* right = node->right;
            delete node;
            node = right;
        }
    }
}

BST::BST() : root(NULL), size(0) {}

BST::~BST() {
    destroyTree(root);
}

void BST::insert(int value) {
    if (root == NULL) {
        root = new Node(value);
        ++size;
        return;
    }

    Node* current = root;
    Node* parent = NULL;

    while (current != NULL) {
        parent = current;
        if (value < current->data) {
            current = current->left;
        } else if (value > current->data) {
            current = current->right;
        } else {
            current->count++;
            ++size;
            return;
        }
    }

    Node* newNode = new Node(value);
    if (value < parent->data) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    ++size;
}

bool BST::find(int value, unsigned int& comparisons) const {
    Node* current = root;
    comparisons = 0;

    while (current != NULL) {
        comparisons++;

        if (value < current->data) {
            current = current->left;
        } else if (value > current->data) {
            current = current->right;
        } else {
            return true;
        }
    }

    return false;
}

void BST::remove(int value) {
    Node* parent = NULL;
    Node* curr = root;

    while (curr != NULL && curr->data != value) {
        parent = curr;
        if (value < curr->data) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    if (curr == NULL) {
        throw std::invalid_argument("Element not found in the tree");
    }

    if (curr->count > 1) {
        curr->count--;
        --size;
        return;
    }

    if (curr->left != NULL && curr->right != NULL) {
        Node* successor = curr->right;
        Node* successorParent = curr;

        while (successor->left != NULL) {
            successorParent = successor;
            successor = successor->left;
        }

        curr->data = successor->data;
        curr->count = successor->count;

        curr = successor;
        parent = successorParent;
    }

    Node* child = (curr->left != NULL) ? curr->left : curr->right;

    if (parent == NULL) {
        root = child;
    } else if (parent->left == curr) {
        parent->left = child;
    } else {
        parent->right = child;
    }

    delete curr;
    --size;
}

size_t BST::getSize() const {
    return size;
}

bool BST::empty() const {
    return root == NULL;
}

void BST::clear() {
    destroyTree(root);
    root = NULL;
    size = 0;
}