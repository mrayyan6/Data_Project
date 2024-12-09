#pragma once
#include <iostream>
#include "String.h"
using namespace std;

struct node
{
	String data;
	node* next = nullptr;
	node(String d)// Constructor of node
	{
		data = d;
	}
};

class LL
{
public:
	node* head;
	LL() // Constructor of linked list
	{
		head = NULL; // head equal to null
	}
	void insert(String& d)
	{
		if (head == NULL)
		{
			head = new node(d); // insert when head is null 
			return;
		}
		if (d < head->data)
		{
			node* temp = new node(d);// Inserting the node 
			temp->next = head;
			head = temp;
			return;
		}
		node* t = head;
		while (t->next != NULL && t->next->data < d)
		{
			t = t->next; // Moving the t pointer 
		}
		if (t->next == NULL)
		{
			node* temp = new node(d);
			t->next = temp;
			return;
		}
		else if (t->next->data == d)
		{
			return; // If already present 
		}
		node* temp = new node(d);
		temp->next = t->next;
		t->next = temp;
	}
	void remove(String& d)
	{
		if (head == NULL)
		{
			return;
		}
		if (head->data == d)
		{
			node* temp = head;
			head = head->next;
			delete temp; // Deleting the head here 
			return;
		}
		node* t = head;
		while (t->next != NULL && t->next->data < d)
		{
			t = t->next; // Moving the t pointer 
		}
		if (t->next == NULL || (!(t->next->data == d)))
		{
			return;
		}
		node* temp = t->next;
		t->next = t->next->next; // Deletign the node when it is found 
		delete temp;
	}
	String*& find(String& d) // Find 
	{
		node* t = head;
		node* t1 = head->next;
		String* ptr = new String[2];
		while (t1 != NULL) // Finding the node
		{
			if ((t->data < d && t1->data > d) || (t->data > d))
			{
				break;
			}
			t = t->next;
			t1 = t1->next;
		}
		ptr[0] = t->data;
		if (t1)
		{
			ptr[1] = t1->data;
		}
		else
		{
			ptr[1] = "nullptr";
		}
		return ptr; // Returning the Node found
	}
	void write_to_file() // Writing to the file 
	{
		node* t = head;
		fstream file;
		file.open("leafs.txt", ios::out);
		while (t != NULL)
		{
			file << t->data << endl; // Storing the data in the files 
			t = t->next;
		}
		file.close();
	}
	~LL() // Destructor of linked list 
	{
		node* t = head;
		while (t != NULL)
		{
			node* temp = t;
			t = t->next;
			delete temp;
		}
	}
};