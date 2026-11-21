#ifndef BST_H
#define BST_H

#include <iostream>

using namespace std;

class BSTNode
{
public:
    int data;
    BSTNode *left;
    BSTNode *right;

    BSTNode() : data(0), left(nullptr), right(nullptr) {}
    BSTNode(int v) : data(v), left(nullptr), right(nullptr) {}
};

class BST
{
    BSTNode *root;

    void destroyTree(BSTNode *b);
    BSTNode *remove(BSTNode *b, int value);

    int findMin(BSTNode *b);
    int findMax(BSTNode *b);

    int countLeaves(BSTNode *b);

    int sumAtLevel(BSTNode *b, int level);

    void duplicateRight(BSTNode *b);

    void printPathsWithSum(BSTNode *b, int K, int path[], int pathLength, int currentSum, bool &found);

public:

    BST();
    ~BST();

    bool insert(int value);
    bool search(int value);
    bool remove(int value);

    int findMin();
    int findMax();

    int countLeaves();

    int sumAtLevel(int level);

    void duplicateRight();

    void printPathsWithSum(int K);
};

#include "BST.tpp"
#endif

