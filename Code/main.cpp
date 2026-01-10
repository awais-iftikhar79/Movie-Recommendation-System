#include <iostream>
#include <vector>

#include "Movie.h"
#include "Utils.h"
#include "MovieReader.h"
#include "HashMap.h"
#include "StackLL.h"
#include "QueueLL.h"
#include "TitleHash.h"
#include "Sorting.h"
#include "AVLMovies.h"
#include "GraphMovies.h"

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

    AVLMovies avl_rating;

    for (int i = 0; i < (int)movies.size(); i++)
    {
        avl_rating.insert_movie(movies[i].vote_average, i);
    }

    GraphMovies graph;
    int LIMIT = 300; // you can change to 200, 500, etc.
    graph.build_graph(movies, LIMIT);
    cout << "Graph built for first " << graph.size() << " movies (genre-based)" << endl;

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
            cout << "History (movie IDs): ";
            history.display();
        }
        else if (ch == 5)
        {
            int id;
            cout << "Enter movie ID to add: ";
            cin >> id;

            int idx = id_index.search(id);

            if (idx == -1)
            {
                cout << "Movie not found!" << endl;
            }
            else
            {
                watchlist.enqueue(id);
                cout << "Added to watchlist!" << endl;
            }
        }
        else if (ch == 6)
        {
            cout << "Watchlist (movie IDs): ";
            watchlist.display();
        }
        else if (ch == 7)
        {
            int id = watchlist.dequeue();
            if (id != -1)
            {
                int idx = id_index.search(id);
                if (idx != -1)
                {
                    cout << "--------------------------------" << endl;
                    print_movie(movies[idx]);
                    history.push(id);
                }
            }
        }
        else if (ch == 8)
        {
            cout << endl;
            cout << "Sort By:" << endl;
            cout << "1. Popularity" << endl;
            cout << "2. Vote Average" << endl;
            cout << "3. Budget" << endl;
            cout << "Enter: ";

            int mode;
            cin >> mode;

            cout << endl;
            cout << "Algorithm:" << endl;
            cout << "1. Bubble Sort" << endl;
            cout << "2. Merge Sort" << endl;
            cout << "Enter: ";

            int alg;
            cin >> alg;

            int N;
            cout << "Show top N: ";
            cin >> N;

            // make order array: [0..n-1]
            vector<int> order;
            order.reserve(movies.size());
            for (int i = 0; i < (int)movies.size(); i++)
            {
                order.push_back(i);
            }

            // sort order (NOT movies)
            if (alg == 1)
            {
                bubble_sort(order, movies, mode, true);
            }
            else if (alg == 2)
            {
                merge_sort(order, movies, mode, true);
            }
            else
            {
                cout << "Invalid algorithm!" << endl;
                continue;
            }

            show_top(order, movies, mode, N);
        }
        else if (ch == 9)
        {
            int N;
            cout << "Show top N by rating: ";
            cin >> N;

            vector<int> top = avl_rating.top_by_rating(N);

            for (int i = 0; i < (int)top.size(); i++)
            {
                int idx = top[i];
                cout << "--------------------------------" << endl;
                cout << "Rank: " << i + 1 << endl;
                cout << "Title: " << movies[idx].title << endl;
                cout << "Vote Average: " << movies[idx].vote_average << endl;
                cout << "ID: " << movies[idx].id << endl;
            }
        }
        else if (ch == 10)
        {
            int id;
            cout << "Enter movie ID (must be in first " << graph.size() << " movies): ";
            cin >> id;

            int start_idx = id_index.search(id);

            if (start_idx == -1)
            {
                cout << "Movie not found!" << endl;
            }
            else if (start_idx >= graph.size())
            {
                cout << "This movie is outside graph LIMIT. Try another movie ID from first " << graph.size() << " movies." << endl;
            }
            else
            {
                int N;
                cout << "How many recommendations: ";
                cin >> N;

                vector<int> rec = graph.BFS_recommend(start_idx, N);

                if (rec.size() == 0)
                {
                    cout << "No recommendations found!" << endl;
                }
                else
                {
                    cout << "Recommendations (BFS):" << endl;
                    for (int i = 0; i < (int)rec.size(); i++)
                    {
                        int idx = rec[i];
                        cout << "--------------------------------" << endl;
                        cout << "Title: " << movies[idx].title << endl;
                        cout << "Vote Average: " << movies[idx].vote_average << endl;
                        cout << "Popularity: " << movies[idx].popularity << endl;
                    }
                }
            }
        }
        else if (ch == 11)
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
