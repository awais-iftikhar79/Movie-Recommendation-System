#ifndef MOVIEREADER_H
#define MOVIEREADER_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "Movie.h"
#include "Utils.h"

using namespace std;

/*
    load_movies():
    - Opens the CSV file
    - Skips header
    - Reads each row
    - Converts the 9 columns into a Movie object
    - Pushes Movie into vector<Movie>

    Returns:
        true  -> if file loaded successfully
        false -> if file not found / empty
*/
bool load_movies(const string &filename, vector<Movie> &movies)
{
    ifstream fin(filename);

    if (!fin)
    {
        cout << "File not found: " << filename << endl;
        return false;
    }

    string line;

    // Skip header line
    if (!getline(fin, line))
    {
        cout << "Empty file!" << endl;
        return false;
    }

    movies.clear();

    // Read all movie rows
    while (getline(fin, line))
    {
        if (line.size() == 0) continue;

        // Step 1: split row into 9 columns
        vector<string> f = parse_csv_line(line);

        if ((int)f.size() < 9) continue;

        Movie m;

        // Step 2: convert / store columns
        if (!to_int(f[0], m.id)) continue;     // id must be integer
        m.title = f[1];

        // text columns split by |
        m.genres = split_by_pipe(f[2]);
        m.keywords = split_by_pipe(f[3]);
        m.overview = split_by_pipe(f[4]);

        // numeric conversions (if fail, set default)
        if (!to_int(f[5], m.budget)) m.budget = 0;
        if (!to_double(f[6], m.popularity)) m.popularity = 0.0;
        if (!to_double(f[7], m.vote_average)) m.vote_average = 0.0;

        // release date string
        m.release_date = f[8];

        // Step 3: add movie to vector
        movies.push_back(m);
    }

    return true;
}

/*
    print_movie():
    Just prints a movie in a clean way.
*/
void print_movie(const Movie &m)
{
    cout << "ID: " << m.id << endl;
    cout << "Title: " << m.title << endl;

    cout << "Genres: ";
    if (m.genres.size() == 0) cout << "None";
    for (int i = 0; i < (int)m.genres.size(); i++)
    {
        cout << m.genres[i];
        if (i != (int)m.genres.size() - 1) cout << " | ";
    }
    cout << endl;

    cout << "Keywords: ";
    if (m.keywords.size() == 0) cout << "None";
    for (int i = 0; i < (int)m.keywords.size(); i++)
    {
        cout << m.keywords[i];
        if (i != (int)m.keywords.size() - 1) cout << " | ";
    }
    cout << endl;

    cout << "Overview: ";
    if (m.overview.size() == 0) cout << "None";
    for (int i = 0; i < (int)m.overview.size(); i++)
    {
        cout << m.overview[i];
        if (i != (int)m.overview.size() - 1) cout << " | ";
    }
    cout << endl;

    cout << "Budget: " << m.budget << endl;
    cout << "Popularity: " << m.popularity << endl;
    cout << "Vote Average: " << m.vote_average << endl;
    cout << "Release Date: " << m.release_date << endl;
}

#endif
