#ifndef GRAPHMOVIES_H
#define GRAPHMOVIES_H

#include <iostream>
#include <vector>
#include <string>
#include "Movie.h"

using namespace std;

/*
    Graph using Adjacency Matrix
    Node = movie index (0..n-1)

    Edge rule:
        if share at least 1 genre -> connect

    BFS will give similar movies (neighbors and near neighbors)
*/

class GraphMovies
{
private:
    int n;
    vector<vector<int>> A;

    bool share_genre(const Movie &a, const Movie &b)
    {
        for (int i = 0; i < (int)a.genres.size(); i++)
        {
            for (int j = 0; j < (int)b.genres.size(); j++)
            {
                if (a.genres[i] == b.genres[j]) return true;
            }
        }
        return false;
    }

public:
    GraphMovies() { n = 0; }

    void build_graph(const vector<Movie> &movies, int LIMIT)
    {
        n = LIMIT;
        if (n > (int)movies.size()) n = (int)movies.size();

        A.assign(n, vector<int>(n, 0));

        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (share_genre(movies[i], movies[j]))
                {
                    A[i][j] = 1;
                    A[j][i] = 1;
                }
            }
        }
    }

    vector<int> BFS_recommend(int start, int want)
    {
        vector<int> result;

        if (start < 0 || start >= n) return result;

        vector<int> visited(n, 0);
        vector<int> Q;
        int front = 0;

        visited[start] = 1;
        Q.push_back(start);

        while (front < (int)Q.size() && (int)result.size() < want)
        {
            int u = Q[front++];
            for (int v = 0; v < n; v++)
            {
                if (A[u][v] == 1 && visited[v] == 0)
                {
                    visited[v] = 1;
                    Q.push_back(v);

                    if (v != start)
                    {
                        result.push_back(v);
                        if ((int)result.size() == want) break;
                    }
                }
            }
        }

        return result;
    }

    int size()
    {
        return n;
    }
};

#endif
