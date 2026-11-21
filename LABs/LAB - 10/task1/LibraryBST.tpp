#include "LibraryBST.h"

LibraryBST::LibraryBST()
{
    root = nullptr;
}

void LibraryBST::destroyTree(BookNode *r)
{
    if (r == nullptr)
    {
        return;
    }

    destroyTree(r->left);
    destroyTree(r->right);

    delete r;
}

LibraryBST::~LibraryBST()
{
    destroyTree(root);
}

bool LibraryBST::addBook(int id,string ti,string aut,double pri)
{
    if (root == nullptr)
    {
        root = new BookNode(id,ti,aut,pri);
        return true;
    }

    BookNode *cur = root;
    BookNode *p = nullptr;

    while (cur != nullptr)
    {
        if (id < cur->bookID)
        {
            p = cur;
            cur = cur->left;
        }
        else if ( id > cur->bookID )
        {
            p = cur;
            cur = cur->right;
        }
        else
        {
            return false;
        }
    }
    if (id < p->bookID)
    {
        p->left = new BookNode(id, ti, aut, pri);
        return true;
    }
    else
    {
        p->right = new BookNode(id, ti, aut, pri);
        return true;
    }
}

bool LibraryBST::findBook(int id)
{
    if (!root)
    {
        return false;
    }

    BookNode *cur = root;
    while (cur != nullptr)
    {
        if (cur->bookID == id)
        {
            return true;
        }
        if (cur->bookID > id)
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

void LibraryBST::showCatalog(BookNode *r)
{
    if (r == nullptr)
    {
        return;
    }

    showCatalog(r->left);
    cout << "book id : " << r->bookID << endl;
    cout  << "book title : " << r->title << endl;
    cout << "book author : " << r->author << endl;
    cout << "book price : " << r->price << endl;
    cout << "\n\n"; 
    showCatalog(r->right);
}

void LibraryBST::showCatalog()
{
    showCatalog(root);
}

BookNode* LibraryBST::findMin(BookNode *r)
{
    if (r == nullptr)
    {
        return nullptr;
    }

    while (r->left != nullptr)
    {
        r = r->left;
    }

    return r;
}

BookNode* LibraryBST::remove(BookNode *r, int id)
{
    if (r == nullptr)
    {
        return nullptr;
    }

    if (id < r->bookID)
    {
        r->left = remove(r->left, id);
    }
    else if (id > r->bookID)
    {
        r->right = remove(r->right, id);
    }
    else
    {
        if (r->left == nullptr && r->right == nullptr)
        {
            delete r;
            return nullptr;
        }
        else if (r->left == nullptr)
        {
            BookNode *temp = r->right;
            delete r;
            return temp;
        }
        else if (r->right == nullptr)
        {
            BookNode *temp = r->left;
            delete r;
            return temp;
        }
        else
        {
            BookNode *temp = findMin(r->right);

            r->bookID = temp->bookID;
            r->title = temp->title;
            r->author = temp->author;
            r->price = temp->price;

            r->right = remove(r->right, temp->bookID);
        }
    }

    return r;
}

bool LibraryBST::removeBook(int id)
{
    if (!findBook(id))
    {
        return false;
    }

    root = remove(root, id);

    return true;
}

void LibraryBST::countRange(BookNode *r, double a, double b)
{
    if (r == nullptr)
    {
        return;
    }
    
    queue<BookNode*> q;

    q.push(r);

    while (!q.empty())
    {
        BookNode *t = q.front();
        if (t->price >= a && t->price <= b)
        {
            cout << "book id : " << t->bookID << endl;
            cout << "book title : " << t->title << endl;
            cout << "book author : " << t->author << endl;
            cout << "book price : " << t->price << endl;
            cout << "\n\n";
        }
        q.pop();
        if (t->left != nullptr)
        {
            q.push(t->left);
        }
        if (t->right != nullptr)
        {
            q.push(t->right);
        }
    }
}

void LibraryBST::displayByPrice(double minPrice, double maxPrice)
{
    if ( !root )
    {
        return;
    }
    countRange(root,minPrice,maxPrice);
}


