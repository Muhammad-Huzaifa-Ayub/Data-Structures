#ifndef AVLBST_H
#define AVLBST_H

#include"Node.h"
#include <iostream>
#include <algorithm>
#include <queue>

template<class T>
class AVL
{
private:
	Node<T>* root;

	Node<T>* insert_helper(Node<T>*r, T v)
	{
		if(!r)
		{
			r = new Node<T>(v);
			return balance(r);
		}

		if(v < r->info)
		{
			r->left = insert_helper(r->left,v);
		}
		else if(v > r->info)
		{
			r->right = insert_helper(r->right,v);
		}

		return balance(r);
	}

	void clear_helper(Node<T>* r)
	{
		if(!r)
		{
			return;
		}

		clear_helper(r->left);
		clear_helper(r->right);
		delete r;
		r = nullptr;
	}

	void PostOrder_helper(Node<T>* r)
	{
		if(!r)
		{
			return;
		}

		PostOrder_helper(r->left);
		PostOrder_helper(r->right);
		std::cout << r->info << " ";
	}

	void PreOrder_helper(Node<T>* r)
	{
		if(!r)
		{
			return;
		}

		std::cout << r->info << " ";
		PreOrder_helper(r->left);
		PreOrder_helper(r->right);
	}

	void InOrder_helper(Node<T>* r)
	{
		if(!r)
		{
			return;
		}  

		InOrder_helper(r->left);
		std::cout << r->info << " ";
		InOrder_helper(r->right);
	}

	void LevelOrder_helper(Node<T>*r)
	{
		if(!r)
		{
			return;
		}

		std::queue<Node<T>*> que;
		que.push(r);
		while (!que.empty())
		{
			Node<T>* tempNode = que.front();
			que.pop();
			std::cout << tempNode->info << " ";
			if(tempNode->left)
			{
				que.push(tempNode->left);
			}
			if(tempNode->right)
			{
				que.push(tempNode->right);
			}
		}
	}

	Node<T>* findmin(Node<T>* r)
	{
		if(!r)
		{
			return r;
		}

		Node<T>*temp = r;
		while(temp->left != nullptr)
		{
			temp = temp->left;
		} 

		return temp;
	}

	Node<T>* findmax(Node<T>* r)
	{
		if(!r)
		{
			return r;
		}

		Node<T>*temp = r;
		while(temp->right != nullptr)
		{
			temp = temp->right;
		} 

		return temp;
	}


	Node<T>* remove(Node<T>* r, T node)
	{
		if(r == nullptr)
			return r;

		if(r->info > node)
		{
			r->left = remove(r->left, node);
		}
		else if(r->info < node)
		{
			r->right = remove(r->right, node);
		}
		else
		{
			if(r->left == nullptr && r->right == nullptr)
			{
				delete r;
				return nullptr;
			}
			else if(r->left == nullptr)
			{
				Node<T>* temp = r->right;
				delete r;
				return temp;
			}
			else if(r->right == nullptr)
			{
				Node<T>* temp = r->left;
				delete r;
				return temp;
			}
			else
			{
				Node<T>* temp = findmin(r->right);
				r->info = temp->info;
				r->right = remove(r->right,temp->info);

			}
		}
		return balance(r);
	}

	int getheight(Node<T>* r) const
	{
		if(r)
		{
			return r->height;
		}

		return 0;
	}

	void updateHeight(Node<T>* r)
	{
		if(r)
		{
			r->height = 1 + std::max(getheight(r->left), getheight(r->right));
		}
	}

	int getBalanceFactor(Node<T>* r) const 
	{
    	return r ? getheight(r->left) - getheight(r->right) : 0;
	}

	Node<T>* rightRotate(Node<T>* n)
	{
		Node<T>* temp = n->left;
		n -> left = temp->right;
		temp -> right = n;
		updateHeight(n);
		updateHeight(temp);
		return temp;
	}

	Node<T>* leftRotate(Node<T>* n)
	{
		Node<T>* temp = n->right;
		n -> right = temp->left;
		temp -> left = n;
		updateHeight(n);
		updateHeight(temp);
		return temp;
	}

	Node<T>* balance(Node<T>* n)
	{
		updateHeight(n);
		int balanceFactor = getBalanceFactor(n);

		if(balanceFactor > 1)
		{
			int leftBalanceFactor = getBalanceFactor(n->left);
			if(leftBalanceFactor < 0)
				n->left = leftRotate(n->left);
			n = rightRotate(n);
		}
		else if(balanceFactor < -1)
		{
			int rightBalanceFactor = getBalanceFactor(n->right);
			if(rightBalanceFactor > 0)
				n->right = rightRotate(n->right);
			n = leftRotate(n);
		}
		return n;
	}

	bool  isBalanced(Node<T>* n)
	{
		if(!n)
		{
			return true;
		}
		int balanceFactor = getBalanceFactor(n);
		if(balanceFactor > 1 || balanceFactor < -1)
		{
			return false;
		}

		return isBalanced(n->left) && isBalanced(n->right);
	}

	Node<T>* copy_helper(const Node<T>* r)
	{
	    if (!r)
	    {
	        return nullptr;
	    }

	    Node<T>* newNode = new Node<T>(r->info);
	    newNode->height = r->height;
	    newNode->left = copy_helper(r->left);
	    newNode->right = copy_helper(r->right);
	    return newNode;
	}

public:
	AVL()
	{
		root = nullptr;
	}

	AVL(T value)
	{
		root = new Node<T>(value);
	}

	void setRoot(T r)
	{
		if(!root)
		{
			root = new Node<T>(r);
		}
	}

	void insert(T c)
	{
		root = insert_helper(root,c);
	}

	void clear()
	{
		if(root)
		{
			clear_helper(root);
			root = nullptr;
		}
	}


	AVL(const AVL<T>& other)
	{
	    root = copy_helper(other.root);
	}


	AVL<T>& operator=(const AVL<T>& other)
	{
	    if (this != &other)
	    {
	        clear();
	        root = copy_helper(other.root);
	    }
	    return *this;
	}


	~AVL()
	{
		clear();
	}

	bool SearchExistence(T key)
	{
		if(!root)
		{
			return false;
		}

		Node<T>*curr = root;
		while(curr!= nullptr)
		{
			if(curr -> info == key)
			{
				return true;
			}
			else if(key < curr->info)
			{
				curr = curr->left;
			}
			else
			{
				curr = curr->right;
			}
		}

		return false;
	}

	Node<T>* Search(T key)
	{
		if(!root)
		{
			return nullptr;
		}

		Node<T>*curr = root;
		while(curr!= nullptr)
		{
			if(curr -> info == key)
			{
				return curr;
			}
			else if(key < curr->info)
			{
				curr = curr->left;
			}
			else
			{
				curr = curr->right;
			}
		}

		return nullptr;
	}

	Node<T>* minimumNode()
	{
		if(!root)
		{
			return nullptr;
		}

		Node<T>*temp = root;
		while(temp->left != nullptr)
		{
			temp = temp->left;
		} 

		return temp;
	}

	Node<T>* maximumNode()
	{
		if(!root)
		{
			return nullptr;
		}

		Node<T>*temp = root;
		while(temp->right != nullptr)
		{
			temp = temp->right;
		} 

		return temp;
	}

	void remove(T node)
	{
		if(root)
		{
			root = remove(root, node);
		}
	}

	void PostOrder()
	{
		if(root)
		{
			PostOrder_helper(root);
		}
	}

	void PreOrder()
	{
		if(root)
		{
			PreOrder_helper(root);
		}
	}

	void InOrder()
	{
		if(root)
		{
			InOrder_helper(root);
		}
	}

	void LevelOrder()
	{
		if(root)
		{
			LevelOrder_helper(root);
		}
	}

	bool isBalanced()
	{
		return isBalanced(root);
	}

};

#endif

