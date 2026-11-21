#include "BST.h"

BST::BST()
{
    root = nullptr;
}

void BST::destroyTree(BSTNode *b)
{
    if (b == nullptr)
    {
        return;
    }

    destroyTree(b->left);
    destroyTree(b->right);

    delete b;
}

BST::~BST()
{
    destroyTree(root);
}

bool BST::insert(int value)
{
    if (root == nullptr)
    {
        root = new BSTNode(value);
        return true;
    }

    BSTNode *cur = root;
    BSTNode *p = nullptr;

    while (cur != nullptr)
    {
        p = cur;

        if (value < cur->data)
        {
            cur = cur->left;
        }
        else
        {
            cur = cur->right;
        }
    }

    if (value < p->data)
    {
        p->left = new BSTNode(value);
    }
    else
    {
        p->right = new BSTNode(value);
    }

    return true;
}

bool BST::search(int value)
{
    BSTNode *cur = root;

    while (cur != nullptr)
    {
        if (cur->data == value)
        {
            return true;
        }
        else if (value < cur->data)
        {
            cur = cur->left;
        }
        else
        {
            cur = cur->right;
        }
    }

    return false;
}

BSTNode *BST::remove(BSTNode *b, int value)
{
    if (b == nullptr)
    {
        return nullptr;
    }

    if (b->data > value)
    {
        b->left = remove(b->left, value);
    }
    else if (b->data < value)
    {
        b->right = remove(b->right, value);
    }
    else
    {
        if (b->left == nullptr && b->right == nullptr)
        {
            delete b;
            return nullptr;
        }
        else if (b->left == nullptr)
        {
            BSTNode *temp = b->right;
            delete b;
            return temp;
        }
        else if (b->right == nullptr)
        {
            BSTNode *temp = b->left;
            delete b;
            return temp;
        }
        else
        {
            BSTNode *temp = b->right;

            while (temp->left != nullptr)
            {
                temp = temp->left;
            }

            b->data = temp->data;
            b->right = remove(b->right, temp->data);
        }
    }

    return b;
}

bool BST::remove(int value)
{
    if (!search(value))
    {
        return false;
    }

    root = remove(root, value);

    return true;
}

int BST::findMin(BSTNode *b)
{
    if (b->left == nullptr)
    {
        return b->data;
    }

    return findMin(b->left);
}

int BST::findMin()
{
    if (root == nullptr)
    {
        cout << "Tree is empty." << endl;
        return -1;
    }

    return findMin(root);
}

int BST::findMax(BSTNode *b)
{
    if (b->right == nullptr)
    {
        return b->data;
    }

    return findMax(b->right);
}

int BST::findMax()
{
    if (root == nullptr)
    {
        cout << "Tree is empty." << endl;
        return -1;
    }

    return findMax(root);
}

int BST::countLeaves(BSTNode *b)
{
    if (b == nullptr)
    {
        return 0;
    }

    if (b->left == nullptr && b->right == nullptr)
    {
        return 1;
    }

    return countLeaves(b->left) + countLeaves(b->right);
}

int BST::countLeaves()
{
    return countLeaves(root);
}

int BST::sumAtLevel(BSTNode *b, int level)
{
    if (b == nullptr)
    {
        return 0;
    }

    if (level == 0)
    {
        return b->data;
    }

    return sumAtLevel(b->left, level - 1) + sumAtLevel(b->right, level - 1);
}

int BST::sumAtLevel(int level)
{
    if (level < 0)
    {
        return 0;
    }

    return sumAtLevel(root, level);
}

void BST::duplicateRight(BSTNode *b)
{
    if (b == nullptr)
    {
        return;
    }

    BSTNode *oldRight = b->right;

    duplicateRight(b->left);
    duplicateRight(oldRight);

    BSTNode *temp = new BSTNode(b->data);

    b->right = temp;
    temp->right = oldRight;
}

void BST::duplicateRight()
{
    duplicateRight(root);
}

void BST::printPathsWithSum(BSTNode *b, int K, int path[], int pathLength, int currentSum, bool &found)
{
    if (b == nullptr || pathLength >= 100)
    {
        return;
    }

    path[pathLength] = b->data;
    currentSum += b->data;
    pathLength++;

    if (b->left == nullptr && b->right == nullptr)
    {
        if (currentSum == K)
        {
            for (int i = 0; i < pathLength; i++)
            {
                cout << path[i];

                if (i != pathLength - 1)
                {
                    cout << " -> ";
                }
            }

            cout << endl;
            found = true;
        }

        return;
    }

    printPathsWithSum(b->left, K, path, pathLength, currentSum, found);
    printPathsWithSum(b->right, K, path, pathLength, currentSum, found);
}

void BST::printPathsWithSum(int K)
{
    int path[100];
    bool found = false;

    printPathsWithSum(root, K, path, 0, 0, found);

    if (!found)
    {
        cout << "No path found with sum " << K << endl;
    }
}

