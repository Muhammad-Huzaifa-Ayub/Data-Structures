#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <iostream>
#include <queue>

using namespace std;

class BookNode{

public:

    int bookID;      // Book's unique ID (must be unique)
    string title;    // Book's title
    string author;   // Book's author
    double price;    // Book's price (Rs.)
    BookNode *left;  // Pointer to the left subtree of a node
    BookNode *right; // Pointer to the right subtree of a node

    BookNode() : bookID{0}, title(""), author(""), price(0), left(nullptr), right(nullptr) {}
    BookNode(int id,string ti, string aut, double pri) : bookID(id), title(ti), author(aut), price(pri), left(nullptr), right(nullptr) {}
};

class LibraryBST
{
    BookNode *root;
    void showCatalog(BookNode* r);
    BookNode* remove(BookNode *r, int id);
    BookNode* findMin(BookNode *r);
    void countRange(BookNode* r, double a, double b);

public:
    LibraryBST();
    void destroyTree(BookNode *r);
    ~LibraryBST();
    bool addBook(int id, string ti, string aut, double pri);
    bool findBook(int id);
    void showCatalog();
    bool removeBook(int id);
    void displayByPrice(double minPrice, double maxPrice);



};

#include "LibraryBST.tpp"
#endif
