There are a couple major parts that are needed to be worked on. 

target = word that you are trying to guess
guess = word the user entered

# Evaluate Guess

When a user enters a word, they should get feedback on each letter in the word.
Grey means that the letter is not in the word
Yellow means that the letter is in the word but **not** in the correct position
Green means that the letter is in the word and in the correct possition
if there are two of the same letter in the guess, but only one in the target. Only one letter should be green/yellow depending on the positioning. But if one is already green, the other letter should not be yellow.

# Solver

Based on the feedback of the guess, the program should tell the user which word is the next best guess. There are two parts to this section, finding the best word and removing all the bad gueses. 

Finding best word, for now I am planning to just remove all the words with grey letters in them, keep all the words with green letters in them, and remove all the words that have a letter x in position where a yellow x was. If guess of (crane) gets feedback: XYGXX, then I know that the word does not have c, n, or, e. Also I know that a has to be in the middle, I also know that I can remove any word that has *n* in the fourth position becuase n is yellow

Next best guess, last time I just created a score of the count of all the letters, then chose the word with the largest score. I think I will add weights to each letter this time to make it more fair, I am not 100% about the implementation of this yet. 

# GUI / CLI
Users have to be able to see their feedback, previous guess, guesses remaining. I do not know if I will do a GUI or CLI yet. CLI is easier though.

# File Structure

main.cpp is just going to be the menu that shows you your options then calls whatever function it needs, it should have minimal code and be more structural than technical.

game.cpp will hold all the game logic: evaluting your guess, keeping track of how many moves you have left, how many letters are in what state, choosing the random word. 

words.txt, the list of possible words