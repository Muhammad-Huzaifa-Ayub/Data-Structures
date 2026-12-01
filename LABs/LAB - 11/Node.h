#ifndef AVLNODE_H
#define AVLNODE_H

template<class T>
class Node
{
public:
	T info;
	Node<T>* left;
	Node<T>* right;
	int height;

	Node()
	{
		left = nullptr;
		right = nullptr;
		height = 1;
	}
	Node(T value)
	{
		left = nullptr;
		right = nullptr;
		info = value;
		height = 1;
	}
};
#endif

