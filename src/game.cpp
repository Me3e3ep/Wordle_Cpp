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

int cull_grey_letter(char c_letter, vector<string> &v_word_list)
{
    for (size_t i = 0; i < v_word_list.size();)
    {
        if (v_word_list[i].find(c_letter) == string::npos)
        {
            // Letter does not exist in word, therefore we should not eliminate it
            i++;
        }
        else
        {
            // Letter does exist in word
            string temp = v_word_list[v_word_list.size() - 1];
            v_word_list[v_word_list.size() - 1] = v_word_list[i];
            v_word_list[i] = temp;
            v_word_list.pop_back();
        }
    }

    return 0;
}

int cull_green_letter(char c_letter, vector<string> &v_word_list, size_t s_index)
{
    for (size_t i = 0; i < v_word_list.size();)
    {
        if (v_word_list[i][s_index] == c_letter)
        {
            // Letter in word matches target
            i++;
        }
        else
        {
            // Letter in word does not matche target
            string temp = v_word_list[v_word_list.size() - 1];
            v_word_list[v_word_list.size() - 1] = v_word_list[i];
            v_word_list[i] = temp;
            v_word_list.pop_back();
        }
    }

    return 0;
}

int cull_yellow_letter(char c_letter, vector<string> &v_word_list, size_t s_index)
{
    for (size_t i = 0; i < v_word_list.size();)
    {
        if (v_word_list[i][s_index] == c_letter)
        {
            // Letter in word matches target
            string temp = v_word_list[v_word_list.size() - 1];
            v_word_list[v_word_list.size() - 1] = v_word_list[i];
            v_word_list[i] = temp;
            v_word_list.pop_back();
        }
        else
        {
            // Letter in word does not matche target
            i++;
        }
    }

    return 0;
}

int cull_list(pair<string, string> &p_word)
{
    static string s_previous_target;
    static vector<string> v_all_possible_words; // Make v_all_possible_words static so that we only have to load it once per game.
    static vector<string> v_possible_words_left;
    if (v_all_possible_words.empty()) // Open file and add words to v_possible_words
    {
        ifstream file("words_small.txt");
        if (!file.is_open())
        {
            cout << "Failed to open file" << endl;
            return 1;
        }

        string s_line;

        while (getline(file, s_line))
        {
            v_all_possible_words.push_back(s_line);
        }

        file.close();
    }

    if (s_previous_target != s_target)
    {
        v_possible_words_left = v_all_possible_words;
        s_previous_target = s_target;
    }

    // Remove words with grey letters

    for (size_t i = 0; i < WORD_LENGTH; i++)
    {
        char c_letter_color = p_word.second[i];
        if (c_letter_color == 'X')
        {
            bool pass = false;
            for (size_t j = 0; j < WORD_LENGTH; j++)
            {
                if (p_word.first[j] == p_word.first[i])
                {
                    if (p_word.second[j] == 'Y' || p_word.second[j] == 'G')
                    {
                        pass = true;
                    }
                }
            }
            if (pass)
            {
                continue;
            }
        }
        switch (c_letter_color)
        {
        case 'G':
            cout << "Handle green letter: " << i << endl;
            // Handle green letter
            cull_green_letter(p_word.first[i], v_possible_words_left, i);
            continue;

        case 'Y':
            cout << "Handle yellow letter: " << i << endl;
            // Handle yellow letter
            cull_yellow_letter(p_word.first[i], v_possible_words_left, i);
            continue;

        case 'X':
            // Handle grey letter
            cout << "Handle grey letter: " << i << endl;
            cull_grey_letter(p_word.first[i], v_possible_words_left);
            continue;
        }
    }

    // XXXXX
    // crane

    for (size_t i = 0; i < v_possible_words_left.size(); i++)
    {
        cout << v_possible_words_left[i] << " | ";
    }
    cout << endl;

    return 0;
}

void test_loop(pair<string, string> p_word)
{
    compare_word(p_word);
    cout << p_word.first << "|" << p_word.second << endl;
}

int test_compare_word() // testing functions loop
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

int test_cull_list()
{
    pair<string, string> p_word = {"aacaa", "AAYAA"};
    cull_list(p_word);
    return 0;
}

int main() // Main loop
{
    // pair<string, string> p_word = get_input();

    test_cull_list();
    return 0;
}
