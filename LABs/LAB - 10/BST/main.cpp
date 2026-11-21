#include <iostream>
#include "BST.h"

using namespace std;

int main()
{
    BST<int> tree;

    // Build a sample BST:
    //          50
    //        /    \
    //      30      70
    //     /  \    /  \
    //    20  40  60  80
    //       /      \
    //      35      65

    int values[] = {50, 30, 70, 20, 40, 60, 80, 35, 65};
    for (int v : values)
    {
        tree.insert(v);
    }

    cout << "Tree (In-Order): \n";
    tree.InOrderPrint(); cout << endl;
    cout << "Treee (level-order): \n";
    tree.LevelOrderPrint(); cout << endl;


    return 0;
}
