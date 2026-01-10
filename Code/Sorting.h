#ifndef SORTING_H
#define SORTING_H

#include <iostream>
#include <vector>
#include "Movie.h"

using namespace std;

/*
    SORTING MODULE (IMPORTANT IDEA)

    movies vector should NOT be changed because:
    - Hash_map (id -> index) will become wrong after sorting

    So we make:
        vector<int> order = [0,1,2,3,...]
    and we sort ONLY this order array using movie values.

    Then:
        movies[ order[i] ] gives the i-th movie in sorted order
*/

// choose which field to sort by
// mode = 1 -> popularity
// mode = 2 -> vote_average
// mode = 3 -> budget
double get_value(const Movie &m, int mode)
{
    if (mode == 1) return m.popularity;
    if (mode == 2) return m.vote_average;
    if (mode == 3) return (double)m.budget;
    return 0.0;
}

void swap_int(int &a, int &b)
{
    int t = a;
    a = b;
    b = t;
}

/*
    Bubble Sort on order[]
    Descending = true means highest first
*/
void bubble_sort(vector<int> &order, const vector<Movie> &movies, int mode, bool descending = true)
{
    int n = (int)order.size();
    int flag = 0;

    for (int i = 0; i < n - 1; i++)
    {
        flag = 0;
        for (int j = 0; j < n - 1 - i; j++)
        {
            double a = get_value(movies[order[j]], mode);
            double b = get_value(movies[order[j + 1]], mode);

            if (descending)
            {
                if (a < b)
                {
                    swap_int(order[j], order[j + 1]);
                    flag = 1;
                }
            }
            else
            {
                if (a > b)
                {
                    swap_int(order[j], order[j + 1]);
                    flag = 1;
                }
            }
        }

        if (flag == 0) return; // already sorted
    }
}

/*
    Merge function for Merge Sort on order[]
*/
void merge_order(vector<int> &order, vector<int> &temp, const vector<Movie> &movies,
                 int low, int mid, int high, int mode, bool descending)
{
    int i = low;
    int j = mid + 1;
    int k = low;

    while (i <= mid && j <= high)
    {
        double a = get_value(movies[order[i]], mode);
        double b = get_value(movies[order[j]], mode);

        if (descending)
        {
            if (a >= b) temp[k++] = order[i++];
            else        temp[k++] = order[j++];
        }
        else
        {
            if (a <= b) temp[k++] = order[i++];
            else        temp[k++] = order[j++];
        }
    }

    while (i <= mid)  temp[k++] = order[i++];
    while (j <= high) temp[k++] = order[j++];

    for (int x = low; x <= high; x++)
    {
        order[x] = temp[x];
    }
}

void merge_sort_rec(vector<int> &order, vector<int> &temp, const vector<Movie> &movies,
                    int low, int high, int mode, bool descending)
{
    if (low < high)
    {
        int mid = low + (high - low) / 2;

        merge_sort_rec(order, temp, movies, low, mid, mode, descending);
        merge_sort_rec(order, temp, movies, mid + 1, high, mode, descending);

        merge_order(order, temp, movies, low, mid, high, mode, descending);
    }
}

/*
    Public Merge Sort function
*/
void merge_sort(vector<int> &order, const vector<Movie> &movies, int mode, bool descending = true)
{
    if (order.size() == 0) return;

    vector<int> temp(order.size());
    merge_sort_rec(order, temp, movies, 0, (int)order.size() - 1, mode, descending);
}

/*
    Show top N movies from sorted order
*/
void show_top(const vector<int> &order, const vector<Movie> &movies, int mode, int N)
{
    if (N > (int)order.size()) N = (int)order.size();

    for (int i = 0; i < N; i++)
    {
        int idx = order[i];
        cout << "--------------------------------" << endl;
        cout << "Rank: " << i + 1 << endl;
        cout << "ID: " << movies[idx].id << endl;
        cout << "Title: " << movies[idx].title << endl;

        if (mode == 1) cout << "Popularity: " << movies[idx].popularity << endl;
        if (mode == 2) cout << "Vote Average: " << movies[idx].vote_average << endl;
        if (mode == 3) cout << "Budget: " << movies[idx].budget << endl;
    }
}

#endif
