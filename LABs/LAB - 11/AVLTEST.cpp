#include <iostream>
#include "AVL.h"

void printStatus(const std::string& label, AVL<int>& tree)
{
    std::cout << "=== " << label << " ===\n";
    std::cout << "PreOrder : "; tree.PreOrder(); std::cout << "\n";
    std::cout << "PostOrder  : "; tree.PostOrder();  std::cout << "\n";
    std::cout << "InOrder  : "; tree.InOrder();  std::cout << "\n";
    std::cout << "LevelOrder  : "; tree.LevelOrder();  std::cout << "\n";
    std::cout << "Balanced : " << (tree.isBalanced() ? "Yes" : "No") << "\n\n";
}

int main()
{
    AVL<int> tree;

    // 1. Insertions (triggers RR, RL, and LR rotations)
    int values[] = {10, 20, 30, 40, 50, 25};
    for (int v : values)
    {
        tree.insert(v);
    }
    printStatus("After Insertions", tree);

    // 2. Search, Min, and Max
    std::cout << "=== Search & Bounds ===\n";
    std::cout << "Search 25 : " << (tree.SearchExistence(25) ? "Found" : "Not Found") << "\n";
    std::cout << "Search 99 : " << (tree.SearchExistence(99) ? "Found" : "Not Found") << "\n";
    std::cout << "Min Value : " << tree.minimumNode()->info << "\n";
    std::cout << "Max Value : " << tree.maximumNode()->info << "\n\n";

    // 3. Deletion (triggers rebalancing)
    tree.remove(10);
    tree.remove(20);
    printStatus("After Removing 10 and 20", tree);

    // 4. Rule of Three (Deep Copy & Assignment)
    AVL<int> copiedTree(tree);      // Copy constructor
    AVL<int> assignedTree;
    assignedTree = tree;            // Copy assignment operator

    copiedTree.insert(100);         // Modify only the copy
    assignedTree.remove(50);        // Modify only the assigned tree

    printStatus("Original Tree (should be unchanged)", tree);
    printStatus("Copied Tree (added 100)", copiedTree);
    printStatus("Assigned Tree (removed 50)", assignedTree);

    return 0;
}