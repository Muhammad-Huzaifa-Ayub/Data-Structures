#include <iostream>
#include "LibraryBST.h"

using namespace std;

int main()
{
    LibraryBST lib;
    cout << "working";

    lib.addBook(101,"C++","Ali",79.0);
    lib.addBook(103, "python", "Asad", 69.0);
    lib.addBook(102, "calculus", "Zain", 55.0);
    cout << "\nbook has been added\n\n";

    cout << "Find book ( BookID = 102 ) : " << lib.findBook(102) << endl << endl;

    lib.showCatalog();

    lib.removeBook(101);
    cout << "after removing 101 Book id : \n";
    lib.showCatalog();

    cout << "Showing books in range : \n";
    lib.displayByPrice(0,70);

    
    return 0;
}
