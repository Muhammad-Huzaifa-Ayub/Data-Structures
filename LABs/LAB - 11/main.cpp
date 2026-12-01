#include <iostream>
#include "BST.h"

using namespace std;

int main()
{
    BST<int> tree;

    //   BST:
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
    tree.InOrderPrint();
    cout << endl;
    cout << "Treee (level-order): \n";
    tree.LevelOrderPrint();
    cout << endl;

    BST<int> bst;

    vector<int> in1 = {1, 2, 3, 4, 5, 6};
    vector<int> pre1 = {3, 1, 2, 5, 4, 6};

    bst.construct_from_traversals(in1, pre1);

    cout << "\nIn-order traversal (Example 1): \n";
    bst.InOrderPrint();

    cout << "\nPost-order traversal (Example 1): \n";
    bst.PostOrderPrint();

    BST<int> bst2;

    vector<int> in2 = {5, 10, 15, 25, 27, 30, 35, 40, 45, 50, 52, 55, 60, 65, 70, 75, 80, 85, 90, 100};

    vector<int> pre2 = {50, 25, 10, 5, 15, 40, 30, 27, 35, 45, 75, 60, 55, 52, 65, 70, 90, 80, 85, 100};

    bst2.construct_from_traversals(in2, pre2);

    cout << "\nIn-order traversal (Example 2): \n";
    bst2.InOrderPrint();

    cout << "\nPost-order traversal (Example 2): \n";
    bst2.PostOrderPrint();

    BST<int> bt;
    int arr[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int n = sizeof(arr) / sizeof(arr[0]);
    cout << "\n\nBalancedBST";
    bt.CreateBalancedBST(arr, 0, n - 1);
    cout << "\nPre-order: \n";
    bt.PreOrderPrint();
    cout << "\nIn-order: \n";
    bt.InOrderPrint();
    cout << "\nPost-order: \n";
    bt.PostOrderPrint();

    cout << "\n\n\n";

    BST<int> bstt;
    bstt.insert(1);
    bstt.insert(5);
    bstt.insert(10);
    bstt.insert(20);
    bstt.insert(25);
    bstt.insert(30);
    bstt.insert(35);
    bstt.insert(40);
    bstt.insert(45);

    cout << "Original BST Height: "; bstt.getHeight(); cout << endl;
    cout << "\nOriginal BST (Inorder): ";
    bstt.InOrderPrint();
    cout << "\nOriginal BST Pre-order: ";
    bstt.PreOrderPrint();
    cout << "\nOriginal BST Post-order: ";
    bstt.PostOrderPrint();
    bstt.createPerfectTree();
    cout << "\nHeight After DSW: "; bstt.getHeight(); cout << endl;
    cout << "\nBalanced BST using DSW (Inorder): ";
    bstt.InOrderPrint();
    cout << "\nBalanced BST using (DSWPre-order:) ";
    bstt.PreOrderPrint();
    cout << "\nBalanced BST using DSW (Post-order:) ";
    bstt.PostOrderPrint();

    return 0;
}
