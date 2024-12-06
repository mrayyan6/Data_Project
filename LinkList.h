#pragma once
#include <iostream>
#include "String.h"
using namespace std;

struct node
{
	String data;
	node* next = nullptr;
	node(String& d)
	{
		data = d;
	}
};

class LL
{
public:
	node* head;
	LL()
	{
		head = NULL;
	}
    void insert(String& d)
    {
        if (head == NULL)
        {
            head = new node(d);
            return;
        }
        if (d < head->data)
        {
            node* temp = new node(d);
            temp->next = head;
            head = temp;
            return;
        }
        node* t = head;
        while (t->next != NULL && t->next->data < d)
        {	
            t = t->next;
        }
		if (t->next == NULL)
		{
			node* temp = new node(d);
			t->next = temp;
			return;
		}
		else if (t->next->data == d)
		{
			return;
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
			delete temp;
			return;
		}
		node* t = head;
		while (t->next != NULL && t->next->data < d)
		{
			t = t->next;
		}
		if (t->next == NULL || (!(t->next->data == d)))
		{
			return;
		}
		node* temp = t->next;
		t->next = t->next->next;
		delete temp;
	}
	String*& find(String& d)
	{
		node* t = head;
		node* t1 = head->next;
		String* ptr = new String[2];
		while (t1 != NULL)
		{
			if ((t->data < d) && (t1->data > d))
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
		return ptr;
	}
	~LL()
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