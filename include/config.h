#pragma once

constexpr int WORD_LENGTH = 5; // Wordle is based around words that are 5 letters long
constexpr int MAX_ATTEMPTS = 6;

extern std::string s_target;
extern int i_attempts;