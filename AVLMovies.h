#ifndef AVLMOVIES_H
#define AVLMOVIES_H

#include <iostream>
#include <vector>
#include "Movie.h"

using namespace std;

/*
    AVL Tree for Movies (by Vote Average)

    We keep key as int to match your AVL style:
        key = (int)(vote_average * 10 + 0.5)

    Example:
        7.8 -> 78
        6.3 -> 63

    We also store movie index to avoid duplicates:
        compare (key, index)
*/

struct ANode
{
    int key;
    int idx;
    int height;
    ANode *l_child;
    ANode *r_child;

    ANode(int k, int i)
    {
        key = k;
        idx = i;
        height = 1;
        l_child = r_child = nullptr;
    }
};

class AVLMovies
{
private:
    ANode *root;

    int height(ANode *p)
    {
        int hl = (p && p->l_child) ? p->l_child->height : 0;
        int hr = (p && p->r_child) ? p->r_child->height : 0;
        return (hl > hr) ? hl + 1 : hr + 1;
    }

    int balancing_fact(ANode *p)
    {
        int hl = (p && p->l_child) ? p->l_child->height : 0;
        int hr = (p && p->r_child) ? p->r_child->height : 0;
        return hl - hr;
    }

    bool less_pair(int k1, int i1, int k2, int i2)
    {
        if (k1 < k2) return true;
        if (k1 > k2) return false;
        return (i1 < i2);
    }

    ANode *LL_rotation(ANode *p)
    {
        ANode *pl = p->l_child;
        ANode *plr = pl->r_child;

        pl->r_child = p;
        p->l_child = plr;

        p->height = height(p);
        pl->height = height(pl);

        return pl;
    }

    ANode *RR_rotation(ANode *p)
    {
        ANode *pr = p->r_child;
        ANode *prl = pr->l_child;

        pr->l_child = p;
        p->r_child = prl;

        p->height = height(p);
        pr->height = height(pr);

        return pr;
    }

    ANode *LR_rotation(ANode *p)
    {
        ANode *pl = p->l_child;
        ANode *plr = pl->r_child;

        pl->r_child = plr->l_child;
        p->l_child = plr->r_child;

        plr->l_child = pl;
        plr->r_child = p;

        pl->height = height(pl);
        p->height = height(p);
        plr->height = height(plr);

        return plr;
    }

    ANode *RL_rotation(ANode *p)
    {
        ANode *pr = p->r_child;
        ANode *prl = pr->l_child;

        pr->l_child = prl->r_child;
        p->r_child = prl->l_child;

        prl->r_child = pr;
        prl->l_child = p;

        pr->height = height(pr);
        p->height = height(p);
        prl->height = height(prl);

        return prl;
    }

    ANode *insert_node(ANode *p, int key, int idx)
    {
        if (p == nullptr)
        {
            ANode *new_node = new ANode(key, idx);
            return new_node;
        }

        if (less_pair(key, idx, p->key, p->idx))
        {
            p->l_child = insert_node(p->l_child, key, idx);
        }
        else if (less_pair(p->key, p->idx, key, idx))
        {
            p->r_child = insert_node(p->r_child, key, idx);
        }
        else
        {
            return p;
        }

        p->height = height(p);

        if (balancing_fact(p) == 2 && balancing_fact(p->l_child) >= 0)
            return LL_rotation(p);

        if (balancing_fact(p) == -2 && balancing_fact(p->r_child) <= 0)
            return RR_rotation(p);

        if (balancing_fact(p) == 2 && balancing_fact(p->l_child) < 0)
            return LR_rotation(p);

        if (balancing_fact(p) == -2 && balancing_fact(p->r_child) > 0)
            return RL_rotation(p);

        return p;
    }

    void reverse_inorder_collect(ANode *p, vector<int> &out, int &need)
    {
        if (!p || need <= 0) return;

        reverse_inorder_collect(p->r_child, out, need);

        if (need > 0)
        {
            out.push_back(p->idx);
            need--;
        }

        reverse_inorder_collect(p->l_child, out, need);
    }

public:
    AVLMovies() { root = nullptr; }

    int make_key(double vote_avg)
    {
        if (vote_avg < 0) vote_avg = 0;
        int k = (int)(vote_avg * 10 + 0.5);
        return k;
    }

    void insert_movie(double vote_avg, int movie_index)
    {
        int key = make_key(vote_avg);
        root = insert_node(root, key, movie_index);
    }

    vector<int> top_by_rating(int N)
    {
        vector<int> out;
        int need = N;
        reverse_inorder_collect(root, out, need);
        return out;
    }
};

#endif
