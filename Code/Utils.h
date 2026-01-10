#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
using namespace std;

/*
    This file contains helper functions that we will use again and again:
    1) trim()        -> remove extra spaces from start/end
    2) split_by_pipe -> split "A | B | C" into vector<string>
    3) to_int()      -> convert string to int using exception handling
    4) to_double()   -> convert string to double using exception handling
    5) parse_csv_line-> safely split one CSV line into columns (handles quotes)
*/

// simple space check (no cctype)
bool is_space(char c)
{
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

/*
    trim():
    Example:
        "   Hello  "  -> "Hello"
*/
string trim(string s)
{
    int i = 0;
    int j = (int)s.size() - 1;

    while (i <= j && is_space(s[i])) i++;
    while (j >= i && is_space(s[j])) j--;

    if (i > j) return "";
    return s.substr(i, j - i + 1);
}

/*
    split_by_pipe():
    Input:  "Action | Comedy | Drama"
    Output: ["Action", "Comedy", "Drama"]
*/
vector<string> split_by_pipe(string s)
{
    vector<string> out;
    string token = "";

    for (int i = 0; i < (int)s.size(); i++)
    {
        if (s[i] == '|')
        {
            token = trim(token);
            if (token.size() > 0) out.push_back(token);
            token = "";
        }
        else
        {
            token += s[i];
        }
    }

    token = trim(token);
    if (token.size() > 0) out.push_back(token);

    return out;
}

/*
    to_int():
    Converts string -> int using try/catch (exception handling).
    If conversion fails, return false.

    Example:
        "123" -> true, x=123
        "abc" -> false
*/
bool to_int(string s, int &x)
{
    s = trim(s);
    if (s.size() == 0) return false;

    try
    {
        size_t pos;
        x = stoi(s, &pos);

        // if there are extra characters like "123abc"
        if (pos != s.size()) return false;

        return true;
    }
    catch (...)
    {
        return false;
    }
}

/*
    to_double():
    Converts string -> double using try/catch.
*/
bool to_double(string s, double &x)
{
    s = trim(s);
    if (s.size() == 0) return false;

    try
    {
        size_t pos;
        x = stod(s, &pos);

        if (pos != s.size()) return false;

        return true;
    }
    catch (...)
    {
        return false;
    }
}

/*
    parse_csv_line():
    CSV line may contain commas inside quotes:
        1,"Hello, World",Action|Drama, ...
    This function splits correctly.

    Output: vector<string> fields (columns)
*/
vector<string> parse_csv_line(const string &line)
{
    vector<string> fields;
    string cur = "";
    bool in_quotes = false;

    for (int i = 0; i < (int)line.size(); i++)
    {
        char c = line[i];

        // If we see a quote, we toggle in_quotes
        if (c == '"')
        {
            // Handle "" inside quotes (means one quote character)
            if (in_quotes && i + 1 < (int)line.size() && line[i + 1] == '"')
            {
                cur += '"';
                i++;
            }
            else
            {
                in_quotes = !in_quotes;
            }
        }
        // If comma and we are NOT inside quotes -> split column
        else if (c == ',' && !in_quotes)
        {
            fields.push_back(trim(cur));
            cur = "";
        }
        else
        {
            cur += c;
        }
    }

    fields.push_back(trim(cur));
    return fields;
}

#endif
