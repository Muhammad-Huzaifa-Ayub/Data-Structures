#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <iostream>
#include <queue>
#include <vector>
#include<math.h>

using namespace std;

template <typename T>
class Node
{

public:
    T info;
    Node<T> *left;
    Node<T> *right;

    Node() : info{}, left(nullptr), right(nullptr) {}
    Node(T n) : info(n), left(nullptr), right(nullptr) {}
};

template <typename T>
class BST
{
    Node<T> *root;

    Node<T> *copyTree(Node<T> *r);
    void destroyTree(Node<T> *r);
    void PreOrder(Node<T> *r);
    void PostOrder(Node<T> *r);
    void InOrder(Node<T> *r);
    void LevelOrder(Node<T> *r);
    int countInternals(Node<T> *r);
    int countExternals(Node<T> *r);
    int height(Node<T> *r);
    void Parenthesized(Node<T> *r);
    Node<T> *mirrorTree(Node<T> *r);
    void displayDescendents(Node<T> *r);
    void displayAncestors(Node<T> *r);
    Node<T> *findParentPointer(Node<T> *r, Node<T> *target);
    bool isFullBinary(Node<T> *r);
    bool isCompleteBinary(Node<T> *r);
    int Smaller(Node<T> *r, T k);
    int Equal(Node<T> *r, T k);
    int countRange(Node<T> *r, T a, T b);
    T sum_greater(Node<T> *r, T k);
    int countNodesAtLevel(Node<T> *r, int L, int curLevel);
    Node<T> *remove(Node<T> *r, T v);
    Node<T> *findMin(Node<T> *r);
    int findInorderIndex(const T in[], int inStart, int inEnd, T target);
    Node<T> *buildFromPreIn(const T pre[], const T in[], int &preIndex, int inStart, int inEnd);
    void buildTree(const T pre[], const T in[], int size);
    void Backbone(Node<T> *root);

public:
    BST();
    ~BST();
    BST(const BST<T> &other);
    BST<T> &operator=(const BST<T> &other);
    T getRoot();
    void insert(T key);
    Node<T> *Search(T key);
    Node<T> *findNode(Node<T> *r, T v);
    T getParent(T node);
    void PreOrderPrint();
    void PostOrderPrint();
    void InOrderPrint();
    void LevelOrderPrint();
    T findNodeSiblings(T node);
    bool isInternalNode(T node);
    bool isExternalNode(T node);
    int countNodes();
    int countInternalNodes();
    int countExternalNodes();
    void getHeight();
    void displayParenthesizedView();
    BST<T> getMirrorImage();
    void displayDescendents(T node);
    void displayAncestors(T node);
    int widthOfTree();
    T findMax();
    T findMin();
    bool isFullBST();
    bool isCompleteBST();
    int countSmaller(T k);
    int countEqual(T k);
    int countInRange(T a, T b);
    T sumGreater(T k);
    int countNodesAtLevel(int L);
    void remove(T v);
    void construct_from_traversals(vector<int> in_order, vector<int> pre_order);
    void CreateBalancedBST(int *arr, int start, int end);
    void createBackbone();
    void createPerfectTree();
};

#include "BST.tpp"
#endif
