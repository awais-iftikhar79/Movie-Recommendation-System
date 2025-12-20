#ifndef MOVIE_H
#define MOVIE_H

#include <string>
#include <vector>
using namespace std;

struct Movie
{
    int id;
    string title;
    vector<string> genres;
    vector<string> keywords;
    vector<string> overview;
    int budget;
    double popularity;
    double vote_average;
    string release_date;
};

#endif
