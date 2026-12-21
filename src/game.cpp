#include <iostream>
#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_map>
#include "config.h"
#include "main.cpp"
#include <utility>
using namespace std;

void trim_whitespace_and_lower(string &s_word)
{
    for (char &c : s_word)
    {
        c = tolower(static_cast<unsigned char>(c));
    }

    s_word.erase(0, s_word.find_first_not_of(" \t\n\r"));
    s_word.erase(s_word.find_last_not_of(" \t\n\r") + 1);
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
    string s_guess_result;
    string s_word = p_word.first;
    static unordered_map<char, int> m_target;

    if (m_target.empty())
    {
        for (size_t i = 0; i < s_target.size(); i++)
        {
            m_target.insert({s_target[i], i + 1});
        }
    }

    // For debugging
    // for (auto &[key, value] : m_target)
    // {
    //     cout << key << ": " << value << endl;
    // }

    for (char c : s_word)
    {
        int i_pos = m_target[c]; // Result of hash look up, the letter will be at or after this position
        // cout << "char: " << c << " | pos: " << i_pos << endl; // For debugging
        if (i_pos == 0)
        {
            continue;
        }

        int i_true_pos = i_pos - 1; // Map returns 0 when the key is not in the map, but index can also be 0, so we have to first set the index of the letters in 1 indexed count, then move it to 0 indexed count to work properly with strings
        if (s_word[i_true_pos] == s_target[i_true_pos])
        {
            p_word.second[s_word.find(c)] = 'G';
        }
        else
        {
            p_word.second[s_word.find(c)] = 'Y';
        }
    }
}

// int main() // testing functions loop
// {
//     unordered_map<char, int> mMyMap;

//     mMyMap.insert({'a', 1});
//     cout << "a Value: " << mMyMap['a'] << endl;

//     mMyMap.insert({'a', 3});
//     cout << "a Value: " << mMyMap['a'] << endl;

//     return 0;
// }

int main() // Main loop
{
    // pair<string, string> p_word = get_input();
    pair<string, string> p_word = {"crane", "XXXXX"};
    compare_word(p_word);
    cout << p_word.first << "|" << p_word.second << endl;
    return 0;
}
