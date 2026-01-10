#ifndef STACKLL_H
#define STACKLL_H

#include <iostream>
using namespace std;

/*
    Stack (Linked List)
    We will use it for: Recently Viewed Movies (History)
*/

struct SNode
{
    int data;
    SNode *next;
};

class StackLL
{
private:
    SNode *top;

public:
    StackLL() { top = nullptr; }

    bool is_empty()
    {
        return top == nullptr;
    }

    void push(int value)
    {
        SNode *new_node = new SNode;
        new_node->data = value;
        new_node->next = top;
        top = new_node;
    }

    int pop()
    {
        int x = -1;
        if (is_empty())
        {
            cout << "History is empty !" << endl;
            return x;
        }

        SNode *p = top;
        x = top->data;
        top = top->next;
        delete p;
        return x;
    }

    void display()
    {
        if (is_empty())
        {
            cout << "History is empty !" << endl;
            return;
        }

        SNode *p = top;
        while (p)
        {
            cout << p->data << " ";
            p = p->next;
        }
        cout << endl;
    }
};

#endif
