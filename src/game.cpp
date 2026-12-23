#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_map>
#include "config.h"
#include "main.cpp"
#include <vector>
#include <utility>

using namespace std;

int trim_whitespace_and_lower(string &s_word)
{
    for (char &c : s_word)
    {
        c = tolower(static_cast<unsigned char>(c));
    }

    s_word.erase(0, s_word.find_first_not_of(" \t\n\r"));
    s_word.erase(s_word.find_last_not_of(" \t\n\r") + 1);
    return 0;
}

pair<string, string> get_input()
{
    string s_word;
    cout << "Enter your word: ";
    getline(cin, s_word);
    trim_whitespace_and_lower(s_word);

    // Validate input
    while (s_word.length() != WORD_LENGTH)
    {
        cout << "Please enter a 5 letter word: ";
        getline(cin, s_word);
        trim_whitespace_and_lower(s_word);
    }

    pair<string, string> p_word = {s_word, "XXXXX"};

    return p_word;
}

void compare_word(pair<string, string> &p_word)
{
    bool b_used[WORD_LENGTH] = {};
    const string &s_word = p_word.first;

    // Pass to check for green letters
    for (size_t i = 0; i < WORD_LENGTH; i++)
    {
        if (s_word[i] == s_target[i])
        {
            b_used[i] = true;
            p_word.second[i] = 'G';
        }
    }

    // Pass to check for yellow letters
    for (size_t i = 0; i < WORD_LENGTH; i++)
    {
        if (p_word.second[i] == 'G')
        {
            continue;
        }

        for (size_t j = 0; j < WORD_LENGTH; j++)
        {
            if (s_word[i] == s_target[j] && !b_used[j])
            {
                b_used[j] = true;
                p_word.second[i] = 'Y';
                break;
            }
            
        }
    }
}

int cull_list(pair<string, string> p_word)
{
    static vector<string> v_possible_words;
    if (v_possible_words.empty()) // Open file and add words to v_possible_words
    {
        static ifstream file("words.txt");
        if (!file.is_open())
        {
            cout << "Failed to open file" << endl;
            return 1;
        }

        string s_line;

        while (getline(file, s_line))
        {
            v_possible_words.push_back(s_line);
        }

        file.close();
    }

    // XXXXX
    // crane
}

void test_loop(pair<string, string> p_word)
{
    compare_word(p_word);
    cout << p_word.first << "|" << p_word.second << endl;
}

int main() // testing functions loop
{

    vector<pair<string, string>> test_cases = {
        {"apple", "XXXXX"},
        {"ghost", "XXXXX"},
        {"crane", "XXXXX"},
        {"xxxpp", "XXXXX"},
        {"ppppp", "XXXXX"},
        {"aaaaa", "XXXXX"},
        {"eeeee", "XXXXX"},
        {"papal", "XXXXX"},
        {"plate", "XXXXX"},
        {"ample", "XXXXX"},
        {"pxxpx", "XXXXX"},
        {"apppp", "XXXXX"}};

    for (pair<string, string> p_pair : test_cases)
    {
        test_loop(p_pair);
    }
    return 0;
}

// int main() // Main loop
// {
//     // pair<string, string> p_word = get_input();
//     pair<string, string> p_word = {"ample", "XXXXX"};
//     compare_word(p_word);
//     cout << p_word.first << "|" << p_word.second << endl;
//     return 0;
// }
