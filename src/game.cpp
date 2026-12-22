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
    // s_word is the guess that the user entered
    // p_word is a pair containing {word, word feedback} ie {"apple", "XXGYX"}
    string s_guess_result;
    string s_word = p_word.first;
    unordered_map<char, int> m_target;

    if (m_target.empty())
    {
        for (char c : s_target)
        {
            m_target[c]++;
        }
    }

    // For debugging
    // for (auto &[key, value] : m_target)
    // {
    //     cout << key << ": " << value << endl;
    // }

    // The program needs to run two loops of the letters, once to find the green letters, then another to find the yellow letters. If only one loop is used, then yellow letters can be consumed before green letters are found

    for (size_t i = 0; i < WORD_LENGTH; i++)
    {
        char letter = s_word[i];
        int count = m_target[letter];
        // cout << "char: " << letter << " | pos: " << i << endl; // For debugging
        if (count == 0)
        {
            continue;
        }

        // cout << letter << " | " << s_target[i] << endl;  // For debugging
        if (letter == s_target[i])
        {
            p_word.second[i] = 'G';
            m_target[letter]--;
        }
    }

    for (size_t i = 0; i < WORD_LENGTH; i++)
    {
        char letter = s_word[i];
        int count = m_target[letter];
        // cout << "char: " << letter << " | pos: " << i << endl; // For debugging
        if (count == 0)
        {
            continue;
        }
        if (p_word.second[i] != 'G')
        {
            p_word.second[i] = 'Y';
        }
        m_target[letter]--;
    }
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
