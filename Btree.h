//#pragma once
//#include <iostream>
//#include <filesystem>
//#include <fstream>
//using namespace std;
//
//class Btree_nodes
//{
//    Btree_nodes** children;
//    int* keys;  // array of keys
//    int min;    // minimum number of keys
//    int count;  // current key count
//    bool leaf;  // tells whether the node is leaf or not
//public:
//    Btree_nodes(int m, bool l)
//    {
//        min = m;
//        leaf = l;
//        keys = new int[2 * min - 1];
//        children = new Btree_nodes * [2 * min];
//        for (int i = 0; i < 2 * min; i++)
//        {
//            children[i] = NULL;
//        }
//        count = 0;
//    }
//    void insertNonFull(int k)
//    {
//        int i = count - 1;
//        if (leaf == true)
//        {
//            while (i >= 0 && keys[i] > k)
//            {
//                keys[i + 1] = keys[i];
//                i--;
//            }
//            keys[i + 1] = k;
//            count = count + 1;
//        }
//        else
//        {
//            while (i >= 0 && keys[i] > k)
//            {
//                i--;
//            }
//            if (children[i + 1]->count == 2 * min - 1)
//            {
//                splitChild(i + 1, children[i + 1]);
//                if (keys[i + 1] < k)
//                {
//                    i++;
//                }
//            }
//            children[i + 1]->insertNonFull(k);
//        }
//    }
//    void splitChild(int i, Btree_nodes* y)
//    {
//        Btree_nodes* z = new Btree_nodes(y->min, y->leaf);
//        z->count = min - 1;
//        for (int j = 0; j < min - 1; j++)
//        {
//            z->keys[j] = y->keys[j + min];
//        }
//        if (y->leaf == false)
//        {
//            for (int j = 0; j < min; j++)
//            {
//                z->children[j] = y->children[j + min];
//            }
//        }
//        y->count = min - 1;
//        for (int j = count; j >= i + 1; j--)
//        {
//            children[j + 1] = children[j];
//        }
//        children[i + 1] = z;
//        for (int j = count - 1; j >= i; j--)
//        {
//            keys[j + 1] = keys[j];
//        }
//        keys[i] = y->keys[min - 1];
//        count = count + 1;
//    }
//    void traverse()
//    {
//        int i;
//        for (i = 0; i < count; i++)
//        {
//            if (leaf == false)
//            {
//                children[i]->traverse();
//            }
//            cout << " " << keys[i];
//        }
//        if (leaf == false)
//        {
//            children[i]->traverse();
//        }
//    }
//    Btree_nodes* search(int k)
//    {
//        int i = 0;
//        while (i < count && k > keys[i])
//        {
//            i++;
//        }
//        if (keys[i] == k)
//        {
//            return this;
//        }
//        if (leaf == true)
//        {
//            return NULL;
//        }
//        return children[i]->search(k);
//    }
//    int* get_keys()
//    {
//        return keys;
//    }
//    int get_count()
//    {
//        return count;
//    }
//    Btree_nodes** get_children()
//    {
//        return children;
//    }
//    int get_min()
//    {
//        return min;
//    }
//    bool get_leaf()
//    {
//        return leaf;
//    }
//    int get_key(int i)
//    {
//        return keys[i];
//    }
//    Btree_nodes* get_child(int i)
//    {
//        return children[i];
//    }
//    void set_keys(int* _keys)
//    {
//        keys = _keys;
//    }
//    void set_count(int n)
//    {
//        count = n;
//    }
//    void set_children(Btree_nodes** _children)
//    {
//        children = _children;
//    }
//    void set_min(int m)
//    {
//        min = m;
//    }
//    void set_leaf(bool _leaf)
//    {
//        leaf = _leaf;
//    }
//    void set_key(int i, int k)
//    {
//        keys[i] = k;
//    }
//    void set_child(int i, Btree_nodes* child)
//    {
//        children[i] = child;
//    }
//};
//class Btree
//{
//    Btree_nodes* root;
//    int min;
//    int max;
//public:
//    Btree(int m)
//    {
//        root = NULL;
//        min = (m + 1) / 2;
//        //min = m;
//        max = m;
//		// max = 2 * min - 1;
//    }
//    void traverse()
//    {
//        if (root != NULL)
//        {
//            root->traverse();
//        }
//        else
//        {
//            cout << "Empty";
//            return;
//        }
//    }
//    Btree_nodes* search(int k)
//    {
//        if (root == NULL)
//        {
//            return NULL;
//        }
//        else
//        {
//            return root->search(k);
//        }
//    }
//    void insert(int k)
//    {
//        if (root == NULL)
//        {
//            root = new Btree_nodes(min, true);
//            root->set_key(0, k);
//            root->set_count(1);
//        }
//        else
//        {
//            if (root->get_count() == max)
//            {
//                Btree_nodes* s = new Btree_nodes(min, false);
//                s->set_child(0, root);
//                s->splitChild(0, root);
//                int i = 0;
//                if (s->get_key(0) < k)
//                {
//                    i++;
//                }
//                s->get_child(i)->insertNonFull(k);
//                root = s;
//            }
//            else
//            {
//                root->insertNonFull(k);
//            }
//        }
//    }
//};
#pragma once
#include <iostream>
#include <cmath>//for ceil function
using namespace std;

//btree node struct
template <typename t>
struct Btree_node
{

	int order;				//order of the btree
	t* keys;				//array of teh keys
	Btree_node** children;  //array to keep track of the child pointers
	int n = 0;				//current number of keys
	bool leaf;
	Btree_node(int o = 0, t* k = nullptr, Btree_node** c = nullptr, int num = 0, bool l = true)
	{
		order = o;
		if (k == nullptr)
		{
			keys = new t[order];
		}
		else
		{
			keys = k;
		}
		if (c == nullptr)
		{
			children = new Btree_node * [order + 1];
			for (int i = 0; i < order; i++)
			{
				children[i] = nullptr;
			}
		}
		else
		{
			children = c;
		}
		n = num;
		leaf = l;
	}
};

template <typename t>
class Btree
{
public:
	int order;
	int max_keys;		//variable to stor the maximum amount of keys so we can split when limit reached   ceil(m/2-1)----(m-1)
	int max_children;	//variable to stor the maximum amount of children so we can split when limit reached	ceil(m/2)---m
	Btree_node<t>* root;

	Btree(int o, Btree_node<t>* r = nullptr)
	{
		order = o;
		max_keys = o - 1;
		max_children = o;
		root = r;
	}
	//function to sort the keys in incresing order
	void sort(t*& k, int n)
	{
		//bubble sort
		for (int i = 0; i < n - 1; i++)
		{
			for (int j = 0; j < n - 1; j++)
			{
				if (k[j] > k[j + 1])
				{
					int temp = k[i];
					k[i] = k[i + 1];
					k[i + 1] = temp;
				}
			}
		}
	}
	//function to split child in case num of keys exceeded
	void splitChild(Btree_node<t>*& parent, int i)
	{
		//we find the child node that needs to be split
		Btree_node<t>* childToSplit = parent->children[i];
		//we crete the new node 
		Btree_node<t>* new_node = new Btree_node<t>(order);
		new_node->leaf = childToSplit->leaf;
		//we adjust the count of keys on new node
		//we shift half of the keys to the new node
		new_node->n = ceil((order / 2.0)) - 1;
		for (int j = 0; j < int(ceil((order / 2.0))) - 1; j++)
			new_node->keys[j] = childToSplit->keys[j + int(ceil((order / 2.0)))];
		//we then move the child pointers also if it is not a leaf node
		if (!childToSplit->leaf) {
			for (int j = 0; j < ceil((order / 2.0)); j++)
				new_node->children[j] = childToSplit->children[j + int(ceil((order / 2.0)))];
		}
		childToSplit->n = ceil((order / 2.0)) - 1;

		//we adjust the child pointers of the parent node to accomodate the new node
		for (int j = parent->n; j >= i + 1; j--)
			parent->children[j + 1] = parent->children[j];
		parent->children[i + 1] = new_node;

		//promote the middle node to the parent
		for (int j = parent->n - 1; j >= i; j--)
			parent->keys[j + 1] = parent->keys[j];
		parent->keys[i] = childToSplit->keys[int(ceil(order / 2.0)) - 1];

		//update parent key count
		parent->n = parent->n + 1;

	}
	void insertNonFull(t val, Btree_node<t>*& r)
	{
		if (r->leaf)
		{
			//we only insert in leaf node 
			//if node is not leaf we need to recurse to leaf node
			//if there is space we insert the value and then sort it
			r->keys[r->n] = val;
			r->n++;
			sort(r->keys, r->n);
		}
		else
		{
			//we iterate through the keys array to find which child we should go to
			//as soon as we find the key which is greter than our value we know that our value should lie in the child before that key
			int i;
			for (i=0; i < r->n; i++)
			{
				if (val < r->keys[i])
				{
					break;
				}
			}
			//if child to be recursed to is full we need to split the child
			insertNonFull(val, r->children[i]);//we recurse to that child
			if (r->children[i]->n == max_keys + 1)
			{
				splitChild(r, i);
				if (val > r->keys[i])
				i++;
			}
		}	
	}
	void insert(t val)
	{
		insert(val, this->root);
	}
	void insert(t val, Btree_node<t>*& r)
	{
		if (r == nullptr)
		{
			r = new Btree_node<t>(order);
			r->leaf = true;
			r->keys[0] = val;
			r->n = 1;

			return;
		}
		if (r->leaf && r->n == max_keys)
		{
			Btree_node<t>* new_root = new Btree_node<t>(this->order);
			new_root->leaf = false;
			new_root->children[0] = r;
			r = new_root;
			insertNonFull(val, new_root->children[0]);
			splitChild(new_root, 0);
		}
		else
		{
			insertNonFull(val, r);
			//if root node has more than  max keys we need to split the node
			if (r->n == max_keys + 1)
			{
				Btree_node<t>* new_root = new Btree_node<t>(this->order);
				new_root->leaf = false;
				new_root->children[0] = r;
				r = new_root;
				splitChild(new_root, 0);
			}
		}

	}
};