#include "BST.h"

int main()
{
    BST tree;

    tree.insert(40);
    tree.insert(25);
    tree.insert(60);
    tree.insert(15);
    tree.insert(30);
    tree.insert(70);

    cout << "Minimum tracking number: " << tree.findMin() << endl;

    cout << "Maximum tracking number: " << tree.findMax() << endl;

    cout << "Number of leaf nodes: " << tree.countLeaves() << endl;

    cout << "Sum at level 2: " << tree.sumAtLevel(2) << endl;

    cout << "\nSearching tracking number 30:" << endl;

    if (tree.search(30))
    {
        cout << "Parcel found." << endl;
    }
    else
    {
        cout << "Parcel not found." << endl;
    }

    cout << "\nSearching tracking number 100:" << endl;

    if (tree.search(100))
    {
        cout << "Parcel found." << endl;
    }
    else
    {
        cout << "Parcel not found." << endl;
    }

    cout << "\nPaths with sum 95:" << endl;
    tree.printPathsWithSum(95);

    cout << "\nPaths with sum 200:" << endl;
    tree.printPathsWithSum(200);

    cout << "\nRemoving tracking number 25:" << endl;

    if (tree.remove(25))
    {
        cout << "Parcel removed successfully." << endl;
    }
    else
    {
        cout << "Parcel not found." << endl;
    }

    cout << "\nMinimum after removal: " << tree.findMin() << endl;

    cout << "Maximum after removal: " << tree.findMax() << endl;

    cout << "Leaf nodes after removal: " << tree.countLeaves() << endl;

    cout << "\nDuplicating every node as its right child:" << endl;
    tree.duplicateRight();

    cout << "Duplication completed." << endl;

    return 0;
}
