#ifndef TITLEHASH_H
#define TITLEHASH_H

#include <iostream>
#include <string>
#include "Utils.h"
using namespace std;

/*
    FIXED Title Hash:

    Problem:
    - Many different titles can have same hash key (collision)
    - Old search() returned wrong movie because it checked only key

    Solution:
    - Store the normalized title inside each node
    - While searching: match (key AND title)
*/

struct TNode
{
    int key;
    int value;
    string title;
    TNode *next;
};

class TList
{
private:
    TNode *first;

public:
    TList() { first = nullptr; }

    void insert_at_head(int key, int value, string title)
    {
        TNode *new_node = new TNode;
        new_node->key = key;
        new_node->value = value;
        new_node->title = title;
        new_node->next = first;
        first = new_node;
    }

    TNode *Lsearch(int key, string title)
    {
        TNode *p = first;
        while (p)
        {
            if (p->key == key && p->title == title)
            {
                return p;
            }
            p = p->next;
        }
        return nullptr;
    }
};

class TitleHash
{
private:
    int SIZE;
    TList *HT;

    char lower_char(char c)
    {
        if (c >= 'A' && c <= 'Z')
            return c + 32;
        return c;
    }

    string normalize_title(string t)
    {
        t = trim(t);

        // make case-insensitive and remove double spaces
        string out = "";
        bool last_space = false;

        for (int i = 0; i < (int)t.size(); i++)
        {
            char c = lower_char(t[i]);

            if (c == ' ' || c == '\t')
            {
                if (!last_space)
                {
                    out += ' ';
                    last_space = true;
                }
            }
            else
            {
                out += c;
                last_space = false;
            }
        }

        return trim(out);
    }

    int make_key(string title)
    {
        int sum = 0;
        for (int i = 0; i < (int)title.size(); i++)
        {
            sum += (int)title[i];
        }
        if (sum < 0)
            sum = -sum;
        return sum;
    }

    int find_index(int key)
    {
        if (key < 0)
            key = -key;
        return key % SIZE;
    }

public:
    TitleHash(int size = 3000)
    {
        SIZE = size;
        HT = new TList[SIZE];
    }

    void insert(string title, int index_value)
    {
        string t = normalize_title(title);
        int key = make_key(t);
        int idx = find_index(key);

        HT[idx].insert_at_head(key, index_value, t);
    }

    int search(string title)
    {
        string t = normalize_title(title);
        int key = make_key(t);
        int idx = find_index(key);

        TNode *r = HT[idx].Lsearch(key, t);
        if (r)
            return r->value;
        return -1;
    }

    ~TitleHash()
    {
        delete[] HT;
    }
};

#endif
