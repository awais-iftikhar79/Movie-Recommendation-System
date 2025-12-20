#include <iostream>
#include <vector>

#include "Movie.h"
#include "Utils.h"
#include "MovieReader.h"

using namespace std;

int main()
{
    vector<Movie> movies;
    string filename = "clean_movies_9cols.csv";

    if (!load_movies(filename, movies))
    {
        return 0;
    }

    cout << "Movies loaded: " << movies.size() << endl;

    while (true)
    {
        cout << endl;
        cout << "1. View first N movies" << endl;
        cout << "2. Search movie by ID (and save to history)" << endl;
        cout << "3. Search movie by Title (and save to history)" << endl;
        cout << "4. Show History (Stack)" << endl;
        cout << "5. Add movie to Watchlist (Queue)" << endl;
        cout << "6. Show Watchlist (Queue)" << endl;
        cout << "7. Watch Next (Dequeue and show movie)" << endl;
        cout << "8. Sorting (Top N movies)" << endl;
        cout << "9. Top N by Rating using AVL" << endl;
        cout << "10. Recommend movies (Graph BFS by genre)" << endl;
        cout << "11. Exit" << endl;
        cout << "Enter choice: ";

        int ch;
        cin >> ch;

        if (ch == 1)
        {
            int n;
            cout << "Enter N: ";
            cin >> n;

            if (n > (int)movies.size())
                n = (int)movies.size();

            for (int i = 0; i < n; i++)
            {
                cout << "--------------------------------" << endl;
                print_movie(movies[i]);
            }
        }
        else if (ch == 2)
        {
        }
        else if (ch == 3)
        {
        }
        else if (ch == 4)
        {
        }
        else if (ch == 5)
        {
        }
        else if (ch == 6)
        {
        }
        else if (ch == 7)
        {
        }
        else if (ch == 8)
        {
        }
        else if (ch == 9)
        {
        }
        else if (ch == 10)
        {
        }

        else if (ch == 10)
        {
            break;
        }
        else
        {
            cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}
