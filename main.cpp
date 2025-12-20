#include <iostream>
#include <vector>

#include "Movie.h"
#include "Utils.h"
#include "MovieReader.h"
#include "TitleHash.h"
#include "HashMap.h"
#include "StackLL.h"
#include "QueueLL.h"

using namespace std;

int main()
{
    vector<Movie> movies;
    string filename = "clean_movies_9cols.csv";

    if (!load_movies(filename, movies))
    {
        return 0;
    }

    Hash_map id_index(2000);
    for (int i = 0; i < (int)movies.size(); i++)
    {
        id_index.insert(movies[i].id, i);
    }

    TitleHash title_index(3000);
    for (int i = 0; i < (int)movies.size(); i++)
    {
        title_index.insert(movies[i].title, i);
    }

    StackLL history;
    QueueLL watchlist;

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
            int id;
            cout << "Enter movie ID: ";
            cin >> id;

            int idx = id_index.search(id);

            if (idx == -1)
            {
                cout << "Movie not found!" << endl;
            }
            else
            {
                cout << "--------------------------------" << endl;
                print_movie(movies[idx]);
                history.push(id);
            }
        }
        else if (ch == 3)
        {
            cin.ignore();
            string title;
            cout << "Enter movie Title: ";
            getline(cin, title);

            int idx = title_index.search(title);

            if (idx == -1)
            {
                cout << "Movie not found!" << endl;
            }
            else
            {
                cout << "--------------------------------" << endl;
                print_movie(movies[idx]);
                history.push(movies[idx].id);
            }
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
