#pragma once
#include<iostream>
#include"String.h"
using namespace std;

class Node {
public:
	String row;
	String data;
	int color; // 0 for black 1 for red
	Node* left;
    Node* right;
    Node* parent;
	Node()
	{
		row = " ";
		data = " ";
		color = 1;
		left = nullptr;
        right = nullptr;
        parent = nullptr;
	}
	Node(String& dat, String& row1)
	{
		row = row1;
		data = dat;
		color = 1;
        left = nullptr;
        right = nullptr;
        parent = nullptr;
	}
};

class RBT {
public:
	Node* root;
	RBT()
	{
		root = nullptr;
	}
    void insert(String& dat, String& row1)
    {
        Node* pr;
        insert_helper(root, dat, row1, pr);
        root->color = 0;
    }
	void insert_helper(Node*&root,String&dat,String &row1,Node*&pr)
	{

        if (!root)
        {
            root = new Node(dat, row1);
            root->parent = pr;
            
            return ;
        }
        if (dat < root->data)
        {
            insert_helper(root->left, dat, row1,root);
        }
        else if (dat > root->data)
        {
            insert_helper(root->right, dat, row1,root);
        }
        else if (root->data==dat)
        {
            root->row + '/n';
            root->row + row1;
        }
        if (root->color == 1)
        {
            red_conflict(root);
        }


	}
    void red_conflict(Node*&r)
    {
        Node* grand_p = r->parent;
        Node* parent = r;
        if (parent == grand_p->right)// If parent is right child
        {
            Node* uncle = grand_p->left;
            if (uncle && uncle->color == 1)
            {
                grand_p->color = 1;
                parent->color = 0;
                uncle->color = 0;
                r = grand_p;
            }
            else
            {
                if (r == parent->left) {
                    r = parent;
                    rightrotate(r);
                }

                parent->color = 0;
                grand_p->color = 1;
                leftrotate(grand_p);
            }
        }
        else // If parent is Left child
        {
            Node* uncle = grand_p->right;
            if (uncle && uncle->color == 1)
            {
                grand_p->color = 1;
                parent->color = 0;
                uncle->color = 0;
                r = grand_p;
            }
            else
            {
                if (r == parent->left) {
                    r = parent;
                    leftrotate(r);
                }
                parent->color = 0;
                grand_p->color = 1;
                rightrotate(grand_p);
            }
        }

        

    }
    void leftrotate(Node* head)
    {
        Node* temp = head->right;
        head->right = temp->left;
        if (temp->left != NULL) 
        {
            temp->left->parent = head;
        }
        temp->parent = head->parent;
        if (head->parent == nullptr) 
        {
            root = temp;
        }
        else if (head == head->parent->left) 
        {
            head->parent->left = temp;
        }
        else 
        {
            head->parent->right = temp;
        }
        temp->left = head;
        head->parent = temp;
    }
    void rightrotate(Node* head)
    {
        Node* temp = head->left;
        head->left = temp->right;
        if (temp->right != NULL) 
        {
            temp->right->parent = head;
        }
        temp->parent = head->parent;
        if (head->parent == nullptr) 
        {
            root = temp;
        }
        else if (head == head->parent->right) 
        {
            head->parent->right = temp;
        }
        else {
            head->parent->left = temp;
        }
        temp->right = head;
        head->parent = temp;
    }
};
