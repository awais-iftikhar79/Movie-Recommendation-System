#ifndef QUEUELL_H
#define QUEUELL_H

#include <iostream>
using namespace std;

/*
    Queue (Linked List)
    We will use it for: Watchlist
*/

struct QNode
{
    int data;
    QNode *next;
};

class QueueLL
{
private:
    QNode *front;
    QNode *rear;

public:
    QueueLL() { front = nullptr; rear = nullptr; }

    bool is_empty()
    {
        return (front == nullptr);
    }

    void enqueue(int value)
    {
        QNode *new_node = new QNode;
        new_node->data = value;
        new_node->next = nullptr;

        if (front == nullptr)
        {
            front = rear = new_node;
        }
        else
        {
            rear->next = new_node;
            rear = new_node;
        }
    }

    int dequeue()
    {
        int x = -1;

        if (is_empty())
        {
            cout << "Watchlist is empty !" << endl;
            return x;
        }

        QNode *p = front;
        front = front->next;
        x = p->data;
        delete p;

        if (front == nullptr) rear = nullptr;

        return x;
    }

    void display()
    {
        if (is_empty())
        {
            cout << "Watchlist is empty !" << endl;
            return;
        }

        QNode *p = front;
        while (p)
        {
            cout << p->data << " ";
            p = p->next;
        }
        cout << endl;
    }
};

#endif
