#include "AVLTree.h"
#include <iostream>
using namespace std;

AVLTree::AVLTree() {
    root = nullptr;
    count = 0;
    showRotations = false;
}

AVLTree::~AVLTree() {
    clear();
}

int AVLTree::height(AVLNode* node) const {
    if (node == nullptr) return 0;
    return node->height;
}

int AVLTree::balanceFactor(AVLNode* node) const {
    if (node == nullptr) return 0;
    return height(node->left) - height(node->right);
}

void AVLTree::updateHeight(AVLNode* node) {
    int hl = height(node->left);
    int hr = height(node->right);
    node->height = 1 + (hl > hr ? hl : hr);
}

AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);   
    updateHeight(x);
    return x;          
}

AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

// Fix the node if it became unbalanced.
AVLNode* AVLTree::rebalance(AVLNode* node) {
    updateHeight(node);
    int bf = balanceFactor(node);

    if (bf > 1) {                                   
        if (balanceFactor(node->left) < 0) {        // Left-Right case
            if (showRotations) cout << "  [AVL] LR rotation at node " << node->key << endl;
            node->left = rotateLeft(node->left);
        } else if (showRotations) {
            cout << "  [AVL] LL rotation (right rotate) at node " << node->key << endl;
        }
        return rotateRight(node);
    }
    if (bf < -1) {                                  
        if (balanceFactor(node->right) > 0) {       // Right-Left case
            if (showRotations) cout << "  [AVL] RL rotation at node " << node->key << endl;
            node->right = rotateRight(node->right);
        } else if (showRotations) {
            cout << "  [AVL] RR rotation (left rotate) at node " << node->key << endl;
        }
        return rotateLeft(node);
    }
    return node;                                    // already balanced
}

AVLNode* AVLTree::insertNode(AVLNode* node, int key, Incident* data, bool& inserted) {
    if (node == nullptr) {               
        AVLNode* n = new AVLNode;
        n->key = key;
        n->data = data;
        n->height = 1;
        n->left = nullptr;
        n->right = nullptr;
        inserted = true;
        return n;
    }
    if (key < node->key)
        node->left = insertNode(node->left, key, data, inserted);
    else if (key > node->key)
        node->right = insertNode(node->right, key, data, inserted);
    else
        return node;                    

    return rebalance(node);              // balance on the way back up
}

bool AVLTree::insert(int key, Incident* data) {
    bool inserted = false;
    root = insertNode(root, key, data, inserted);
    if (inserted) count++;
    return inserted;
}

AVLNode* AVLTree::minNode(AVLNode* node) const {
    while (node->left != nullptr) node = node->left;
    return node;
}

AVLNode* AVLTree::removeNode(AVLNode* node, int key, bool& removed) {
    if (node == nullptr) return nullptr;   

    if (key < node->key) {
        node->left = removeNode(node->left, key, removed);
    } else if (key > node->key) {
        node->right = removeNode(node->right, key, removed);
    } else {
        removed = true;
        if (node->left == nullptr || node->right == nullptr) {
            AVLNode* child = (node->left != nullptr) ? node->left : node->right;
            delete node;
            return child;                  
        }
        AVLNode* succ = minNode(node->right);
        node->key = succ->key;
        node->data = succ->data;
        bool dummy = false;
        node->right = removeNode(node->right, succ->key, dummy);
    }
    return rebalance(node);
}

bool AVLTree::remove(int key) {
    bool removed = false;
    root = removeNode(root, key, removed);
    if (removed) count--;
    return removed;
}

Incident* AVLTree::search(int key) const {
    AVLNode* curr = root;
    while (curr != nullptr) {
        if (key == curr->key) return curr->data;
        if (key < curr->key) curr = curr->left;
        else curr = curr->right;
    }
    return nullptr;
}

void AVLTree::inorder(AVLNode* node, Incident* arr[], int& index) const {
    if (node == nullptr) return;
    inorder(node->left, arr, index);
    arr[index++] = node->data;
    inorder(node->right, arr, index);
}

int AVLTree::toArray(Incident* arr[]) const {
    int index = 0;
    inorder(root, arr, index);
    return index;
}

void AVLTree::print(AVLNode* node, int indent) const {
    if (node == nullptr) return;
    print(node->right, indent + 8);
    for (int i = 0; i < indent; i++) cout << ' ';
    cout << node->key << " (h=" << node->height << ")" << endl;
    print(node->left, indent + 8);
}

void AVLTree::printTree() const {
    if (root == nullptr) {
        cout << "  (tree is empty)" << endl;
        return;
    }
    print(root, 2);
}

int AVLTree::getHeight() const { return height(root); }
int AVLTree::size() const { return count; }
void AVLTree::setShowRotations(bool show) { showRotations = show; }

void AVLTree::destroy(AVLNode* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void AVLTree::clear() {
    destroy(root);
    root = nullptr;
    count = 0;
}
