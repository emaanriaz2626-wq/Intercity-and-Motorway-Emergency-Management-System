#ifndef AVLTREE_H
#define AVLTREE_H

#include "Incident.h"

struct AVLNode {
    int key;            // incident ID
    Incident* data;     // points to the record in IncidentList
    int height;         // height of this node (for leaf, height = 1)
    AVLNode* left;
    AVLNode* right;
};

class AVLTree {
private:
    AVLNode* root;
    int count;
    bool showRotations;  

    int height(AVLNode* node) const;
    int balanceFactor(AVLNode* node) const;
    void updateHeight(AVLNode* node);
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* rebalance(AVLNode* node);
    AVLNode* insertNode(AVLNode* node, int key, Incident* data, bool& inserted);
    AVLNode* removeNode(AVLNode* node, int key, bool& removed);
    AVLNode* minNode(AVLNode* node) const;
    void inorder(AVLNode* node, Incident* arr[], int& index) const;
    void print(AVLNode* node, int indent) const;
    void destroy(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();

    bool insert(int key, Incident* data);   // false if ID already exists
    bool remove(int key);                   // false if ID not found
    Incident* search(int key) const;        // nullptr if not found
    int toArray(Incident* arr[]) const;     // in-order = sorted by ID
    void printTree() const;                 
    int getHeight() const;
    int size() const;
    void setShowRotations(bool show);
    void clear();
};

#endif
