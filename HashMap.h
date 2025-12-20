#ifndef HASHMAP_H
#define HASHMAP_H

#include <iostream>
using namespace std;

/*
    Hash Map using chaining (Linked List).
    We store: key -> value
    In our project:
        key   = movie id
        value = index in vector<Movie>
*/

struct HNode
{
    int key;
    int value;
    HNode *next;
};

class HList
{
private:
    HNode *first;

public:
    HList() { first = nullptr; }

    void insert_at_head(int key, int value)
    {
        HNode *new_node = new HNode;
        new_node->key = key;
        new_node->value = value;
        new_node->next = first;
        first = new_node;
    }

    HNode *Lsearch(int key)
    {
        HNode *p = first;
        while (p)
        {
            if (p->key == key) return p;
            p = p->next;
        }
        return nullptr;
    }
};

class Hash_map
{
private:
    int SIZE;
    HList *HT;

    int find_index(int key)
    {
        if (key < 0) key = -key;
        return key % SIZE;
    }

public:
    Hash_map(int size = 2000)
    {
        SIZE = size;
        HT = new HList[SIZE];
    }

    void insert(int key, int value)
    {
        int index = find_index(key);
        HT[index].insert_at_head(key, value);
    }

    int search(int key)
    {
        int index = find_index(key);
        HNode *r = HT[index].Lsearch(key);
        if (r) return r->value;
        return -1;
    }

    ~Hash_map()
    {
        delete[] HT;
    }
};

#endif
