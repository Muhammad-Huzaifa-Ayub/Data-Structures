#include "BST.h"

template <typename T>
BST<T>::BST()
{
    root = nullptr;
}

template <typename T>
Node<T> *BST<T>::copyTree(Node<T> *r)
{
    if (r == nullptr)
    {
        return nullptr;
    }

    Node<T> *temp = new Node<T>(r->info);

    temp->left = copyTree(r->left);
    temp->right = copyTree(r->right);

    return temp;
}

template <typename T>
BST<T>::BST(const BST<T> &other)
{
    root = copyTree(other.root);
}

template <typename T>
BST<T> &BST<T>::operator=(const BST<T> &other)
{
    if (this == &other)
    {
        return *this;
    }

    Node<T> *newRoot = copyTree(other.root);

    destroyTree(root);

    root = newRoot;

    return *this;
}

template <typename T>
T BST<T>::getRoot()
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return T{};
    }

    return root->info;
}

template <typename T>
void BST<T>::destroyTree(Node<T> *r)
{
    if (r == nullptr)
    {
        return;
    }

    destroyTree(r->left);
    destroyTree(r->right);

    delete r;
}

template <typename T>
BST<T>::~BST()
{
    destroyTree(root);
}

template <typename T>
void BST<T>::insert(T key)
{
    if (root == nullptr)
    {
        root = new Node<T>(key);
        return;
    }

    Node<T> *cur = root;
    Node<T> *p = nullptr;

    while (cur != nullptr)
    {
        if (key < cur->info)
        {
            p = cur;
            cur = cur->left;
        }
        else
        {
            p = cur;
            cur = cur->right;
        }
    }
    if (key < p->info)
    {
        p->left = new Node<T>(key);
    }
    else
    {
        p->right = new Node<T>(key);
    }
}

template <typename T>
Node<T> *BST<T>::Search(T key)
{
    if (!root)
    {
        return nullptr;
    }

    Node<T> *cur = root;
    while (cur != nullptr)
    {
        if (cur->info == key)
        {
            return cur;
        }
        if (cur->info > key)
        {
            cur = cur->left;
        }
        else
        {
            cur = cur->right;
        }
    }

    return cur;
}

template <typename T>
Node<T> *BST<T>::findNode(Node<T> *r, T v)
{
    Node<T> *cur = r;

    while (cur != nullptr)
    {
        if (cur->info == v)
        {
            return cur;
        }
        else if (cur->info > v)
        {
            cur = cur->left;
        }
        else
        {
            cur = cur->right;
        }
    }

    return nullptr;
}

template <typename T>
T BST<T>::getParent(T node)
{
    Node<T> *target = findNode(root, node);

    if (target == nullptr || target == root)
    {
        cout << "Parent doesn't exist...\n";
        return T{};
    }

    Node<T> *t = findParentPointer(root, target);

    if (t == nullptr)
    {
        return T{};
    }

    return t->info;
}

template <typename T>
void BST<T>::PreOrder(Node<T> *r)
{
    if (r == nullptr)
    {
        return;
    }

    cout << r->info << " ";
    PreOrder(r->left);
    PreOrder(r->right);
}

template <typename T>
void BST<T>::PreOrderPrint()
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return;
    }

    PreOrder(root);
}

template <typename T>
void BST<T>::PostOrder(Node<T> *r)
{
    if (r == nullptr)
    {
        return;
    }

    PostOrder(r->left);
    PostOrder(r->right);
    cout << r->info << " ";
}

template <typename T>
void BST<T>::PostOrderPrint()
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return;
    }

    PostOrder(root);
}

template <typename T>
void BST<T>::InOrder(Node<T> *r)
{
    if (r == nullptr)
    {
        return;
    }

    InOrder(r->left);
    cout << r->info << " ";
    InOrder(r->right);
}

template <typename T>
void BST<T>::InOrderPrint()
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return;
    }

    InOrder(root);
}

template <typename T>
void BST<T>::LevelOrder(Node<T> *r)
{
    queue<Node<T> *> q;

    q.push(r);
    while (!q.empty())
    {
        Node<T> *t = q.front();
        q.pop();
        cout << t->info << " ";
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

template <typename T>
void BST<T>::LevelOrderPrint()
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return;
    }

    LevelOrder(root);
}

template <typename T>
Node<T> *BST<T>::findParentPointer(Node<T> *r, Node<T> *target)
{
    if (r == nullptr || target == nullptr || r == target)
    {
        return nullptr;
    }

    if (r->left == target || r->right == target)
    {
        return r;
    }

    Node<T> *temp = findParentPointer(r->left, target);

    if (temp != nullptr)
    {
        return temp;
    }

    return findParentPointer(r->right, target);
}

template <typename T>
T BST<T>::findNodeSiblings(T node)
{
    Node<T> *target = findNode(root, node);

    if (target == nullptr || target == root)
    {
        cout << "Node has no siblings...\n";
        return T{};
    }

    Node<T> *p = findParentPointer(root, target);

    if (p == nullptr)
    {
        return T{};
    }

    if (p->left == target && p->right != nullptr)
    {
        return p->right->info;
    }

    if (p->right == target && p->left != nullptr)
    {
        return p->left->info;
    }

    cout << "Node has no siblings...\n";
    return T{};
}

template <typename T>
bool BST<T>::isInternalNode(T node)
{
    Node<T> *t = findNode(root, node);

    if (t == nullptr)
    {
        return false;
    }

    return (t->left != nullptr || t->right != nullptr);
}

template <typename T>
bool BST<T>::isExternalNode(T node)
{
    Node<T> *t = findNode(root, node);

    if (t == nullptr)
    {
        return false;
    }

    return (t->left == nullptr && t->right == nullptr);
}

template <typename T>
int BST<T>::countNodes()
{
    if (root == nullptr)
    {
        return 0;
    }

    int count = 0;
    queue<Node<T> *> q;

    q.push(root);

    while (!q.empty())
    {
        Node<T> *cur = q.front();
        q.pop();

        count++;

        if (cur->left != nullptr)
        {
            q.push(cur->left);
        }

        if (cur->right != nullptr)
        {
            q.push(cur->right);
        }
    }

    return count;
}

template <typename T>
int BST<T>::countInternals(Node<T> *r)
{
    if (r == nullptr)
    {
        return 0;
    }

    int count = 0;

    if (r->left != nullptr || r->right != nullptr)
    {
        count = 1;
    }

    return count + countInternals(r->left) + countInternals(r->right);
}

template <typename T>
int BST<T>::countInternalNodes()
{
    if (root == nullptr)
    {
        return 0;
    }

    return countInternals(root);
}

template <typename T>
int BST<T>::countExternals(Node<T> *r)
{
    if (r == nullptr)
    {
        return 0;
    }

    if (r->left == nullptr && r->right == nullptr)
    {
        return 1;
    }

    return countExternals(r->left) + countExternals(r->right);
}

template <typename T>
int BST<T>::countExternalNodes()
{
    if (root == nullptr)
    {
        return 0;
    }

    return countExternals(root);
}

template <typename T>
int BST<T>::height(Node<T> *r)
{
    if (r == nullptr)
    {
        return -1;
    }

    int leftHeight = height(r->left);
    int rightHeight = height(r->right);

    if (leftHeight > rightHeight)
    {
        return 1 + leftHeight;
    }
    else
    {
        return 1 + rightHeight;
    }
}

template <typename T>
void BST<T>::getHeight()
{
    cout << "Height of Tree: " << height(root) << endl;
}

template <typename T>
void BST<T>::Parenthesized(Node<T> *r)
{
    if (r == nullptr)
    {
        return;
    }

    cout << r->info;

    if (r->left != nullptr || r->right != nullptr)
    {
        cout << "(";

        if (r->left != nullptr)
        {
            Parenthesized(r->left);
        }

        cout << ",";

        if (r->right != nullptr)
        {
            Parenthesized(r->right);
        }

        cout << ")";
    }
}

template <typename T>
void BST<T>::displayParenthesizedView()
{
    if (root == nullptr)
    {
        cout << "Tree is empty...\n";
        return;
    }

    Parenthesized(root);
    cout << endl;
}

template <typename T>
Node<T> *BST<T>::mirrorTree(Node<T> *r)
{
    if (r == nullptr)
    {
        return nullptr;
    }

    Node<T> *temp = new Node<T>(r->info);

    temp->left = mirrorTree(r->right);
    temp->right = mirrorTree(r->left);

    return temp;
}

template <typename T>
BST<T> BST<T>::getMirrorImage()
{
    BST<T> mirror;

    mirror.root = mirrorTree(root);

    return mirror;
}

template <typename T>
void BST<T>::displayDescendents(Node<T> *r)
{
    if (r == nullptr)
    {
        return;
    }

    cout << r->info << " ";

    displayDescendents(r->left);
    displayDescendents(r->right);
}

template <typename T>
void BST<T>::displayDescendents(T node)
{
    Node<T> *t = findNode(root, node);

    if (t == nullptr)
    {
        cout << "Node does n't exist...\n";
        return;
    }

    displayDescendents(t->left);
    displayDescendents(t->right);

    cout << endl;
}

template <typename T>
void BST<T>::displayAncestors(Node<T> *r)
{
    if (r == nullptr)
    {
        return;
    }

    cout << r->info << " ";

    displayAncestors(findParentPointer(root, r));
}

template <typename T>
void BST<T>::displayAncestors(T node)
{
    Node<T> *target = findNode(root, node);

    if (target == nullptr)
    {
        cout << "Node doesn't exist...\n";
        return;
    }

    Node<T> *p = findParentPointer(root, target);

    if (p == nullptr)
    {
        cout << "Node has no ancestors...\n";
        return;
    }

    displayAncestors(p);
    cout << endl;
}

template <typename T>
int BST<T>::widthOfTree()
{
    if (root == nullptr)
    {
        return 0;
    }

    queue<Node<T> *> q;

    int width = 0;

    q.push(root);

    while (!q.empty())
    {
        int levelCount = q.size();

        if (levelCount > width)
        {
            width = levelCount;
        }

        for (int i = 0; i < levelCount; i++)
        {
            Node<T> *t = q.front();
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

    return width;
}

template <typename T>
T BST<T>::findMax()
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return T{};
    }

    Node<T> *cur = root;
    while (cur->right != nullptr)
    {
        cur = cur->right;
    }

    return cur->info;
}

template <typename T>
T BST<T>::findMin()
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return T{};
    }

    Node<T> *cur = root;
    while (cur->left != nullptr)
    {
        cur = cur->left;
    }

    return cur->info;
}

template <typename T>
bool BST<T>::isFullBinary(Node<T> *r)
{
    if (r == nullptr)
    {
        return true;
    }

    if ((r->left != nullptr && r->right == nullptr) || (r->left == nullptr && r->right != nullptr))
    {
        return false;
    }

    return (isFullBinary(r->left) && isFullBinary(r->right));
}

template <typename T>
bool BST<T>::isFullBST()
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return false;
    }

    return isFullBinary(root);
}

template <typename T>
bool BST<T>::isCompleteBinary(Node<T> *r)
{
    if (r == nullptr)
    {
        return true;
    }

    queue<Node<T> *> q;
    bool flag = false;

    q.push(r);

    while (!q.empty())
    {
        Node<T> *t = q.front();
        q.pop();

        if (t->left != nullptr)
        {
            if (flag)
            {
                return false;
            }

            q.push(t->left);
        }
        else
        {
            flag = true;
        }

        if (t->right != nullptr)
        {
            if (flag)
            {
                return false;
            }

            q.push(t->right);
        }
        else
        {
            flag = true;
        }
    }

    return true;
}

template <typename T>
bool BST<T>::isCompleteBST()
{

    if (root == nullptr)
    {
        return true;
    }

    return isCompleteBinary(root);
}

template <typename T>
int BST<T>::Smaller(Node<T> *r, T k)
{
    queue<Node<T> *> q;
    int count = 0;

    q.push(r);

    while (!q.empty())
    {
        Node<T> *t = q.front();
        q.pop();
        if (t->info < k)
        {
            count++;
        }
        if (t->left != nullptr)
        {
            q.push(t->left);
        }
        if (t->right != nullptr)
        {
            q.push(t->right);
        }
    }
    return count;
}

template <typename T>
int BST<T>::countSmaller(T k)
{
    if (root == nullptr)
    {
        return 0;
    }

    return Smaller(root, k);
}

template <typename T>
int BST<T>::Equal(Node<T> *r, T k)
{
    queue<Node<T> *> q;
    int count = 0;

    q.push(r);

    while (!q.empty())
    {
        Node<T> *t = q.front();
        q.pop();
        if (t->info == k)
        {
            count++;
        }
        if (t->left != nullptr)
        {
            q.push(t->left);
        }
        if (t->right != nullptr)
        {
            q.push(t->right);
        }
    }
    return count;
}

template <typename T>
int BST<T>::countEqual(T k)
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return 0;
    }

    return Equal(root, k);
}

template <typename T>
int BST<T>::countRange(Node<T> *r, T a, T b)
{
    queue<Node<T> *> q;
    int count = 0;

    q.push(r);

    while (!q.empty())
    {
        Node<T> *t = q.front();
        if (t->info >= a && t->info <= b)
        {
            count++;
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
    return count;
}

template <typename T>
int BST<T>::countInRange(T a, T b)
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return 0;
    }
    int count = countRange(root, a, b);

    return count;
}

template <typename T>
T BST<T>::sum_greater(Node<T> *r, T k)
{
    queue<Node<T> *> q;
    T sum = 0;

    q.push(r);

    while (!q.empty())
    {
        Node<T> *t = q.front();
        if (t->info > k)
        {
            sum = sum + t->info;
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
    return sum;
}

template <typename T>
T BST<T>::sumGreater(T k)
{
    if (root == nullptr)
    {
        cout << "Root does n't exist...\n";
        return 0;
    }

    return sum_greater(root, k);
}

template <typename T>
int BST<T>::countNodesAtLevel(Node<T> *r, int L, int curLevel)
{
    if (r == nullptr)
    {
        return 0;
    }

    if (curLevel == L)
    {
        return 1;
    }

    return countNodesAtLevel(r->left, L, curLevel + 1) + countNodesAtLevel(r->right, L, curLevel + 1);
}

template <typename T>
int BST<T>::countNodesAtLevel(int L)
{
    if (root == nullptr || L < 0)
    {
        return 0;
    }

    return countNodesAtLevel(root, L, 0);
}

template <typename T>
Node<T> *BST<T>::findMin(Node<T> *r)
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

template <typename T>
Node<T> *BST<T>::remove(Node<T> *r, T v)
{
    if (r == nullptr)
    {
        return nullptr;
    }

    if (r->info > v)
    {
        r->left = remove(r->left, v);
    }
    else if (r->info < v)
    {
        r->right = remove(r->right, v);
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
            Node<T> *temp = r->right;
            delete r;
            return temp;
        }
        else if (r->right == nullptr)
        {
            Node<T> *temp = r->left;
            delete r;
            return temp;
        }
        else
        {
            Node<T> *temp = findMin(r->right);
            r->info = temp->info;
            r->right = remove(r->right, temp->info);
        }
    }

    return r;
}

template <typename T>
void BST<T>::remove(T v)
{
    root = remove(root, v);
}

template <typename T>
int BST<T>::findInorderIndex(const T in[], int inStart, int inEnd, T target)
{
    for (int i = inStart; i <= inEnd; i++)
    {
        if (in[i] == target)
        {
            return i;
        }
    }

    return -1;
}

template <typename T>
Node<T> *BST<T>::buildFromPreIn(const T pre[], const T in[], int &preIndex, int inStart, int inEnd)
{
    if (inStart > inEnd)
    {
        return nullptr;
    }

    T rootVal = pre[preIndex++];

    Node<T> *newNode = new Node<T>(rootVal);

    int wallIndex = findInorderIndex(in, inStart, inEnd, rootVal);

    if (wallIndex == -1)
    {
        delete newNode;
        return nullptr;
    }

    newNode->left = buildFromPreIn(pre, in, preIndex, inStart, wallIndex - 1);

    newNode->right = buildFromPreIn(pre, in, preIndex, wallIndex + 1, inEnd);

    return newNode;
}

template <typename T>
void BST<T>::buildTree(const T pre[], const T in[], int size)
{
    destroyTree(root);
    root = nullptr;

    if (size <= 0)
    {
        return;
    }

    int preIndex = 0;

    root = buildFromPreIn(pre, in, preIndex, 0, size - 1);
}

template <typename T>
void BST<T>::construct_from_traversals(
    vector<int> in_order,
    vector<int> pre_order)
{
    if (in_order.size() != pre_order.size())
    {
        cout << "Invalid traversals!\n";
        return;
    }

    if (in_order.empty())
    {
        destroyTree(root);
        root = nullptr;
        return;
    }

    buildTree(pre_order.data(), in_order.data(), (in_order.size()));
}

template <typename T>
void BST<T>::CreateBalancedBST(int *arr, int start, int end)
{

    int mid = (start + end) / 2;
    
    if ( mid < start || mid > end )
    {
        return;
    }

    insert((arr[mid]));

    CreateBalancedBST(arr, start, mid - 1);

    CreateBalancedBST(arr, mid + 1, end);

}

template <class T>
void BST<T>::Backbone(Node<T> *r)
{
    Node<T> *temp = r;
    Node<T> *p = nullptr;
    while (temp != nullptr)
    {
        if (temp->left)
        {
            Node<T> *t_left = temp->left;
            temp->left = t_left->right;
            t_left->right = temp;
            if (!p)
                root = t_left;
            else
                p->right = t_left;
            temp = t_left;
        }
        else
        {
            p = temp;
            temp = temp->right;
        }
    }
}

template <class T>
void BST<T>::createBackbone()
{
    if ( root == nullptr )
    {
        return;
    }

    Backbone(root);
}

template <class T>
void BST<T>::createPerfectTree()
{
    if (root == nullptr)
        return;

    createBackbone();

    int n = countNodes();
    int m = (int)pow(2, (int)log2(n + 1)) - 1;
    int count = n - m;

    while (true)
    {
        Node<T> *parent = nullptr;
        Node<T> *tmp = root;

        for (int i = 0; i < count && tmp && tmp->right; i++)
        {
            Node<T> *child = tmp->right;

            tmp->right = child->left;
            child->left = tmp;

            if (!parent)
                root = child;
            else
                parent->right = child;

            parent = child;
            tmp = child->right;
        }

        if (m <= 1)
            break;

        m /= 2;
        count = m;
    }
}


