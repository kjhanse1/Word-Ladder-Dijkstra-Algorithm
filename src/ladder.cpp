#include "ladder.h"

void error(string word1, string word2, string msg) {
    cout << word1 << word2 << msg << endl;
}

int levenshtein_distance(const std::string& str1, const std::string& str2) {
    if (str1.length() == 0) {return str2.length();}
    if (str2.length() == 0) {return str1.length();}

    char head1 = str1[0]; // extract the first letter of str1
    char head2 = str2[0]; // extract the first letter of str2
    string tail1 = str1.substr(1, str1.length() - 1); // remove the first letter from str1
    string tail2 = str2.substr(1, str2.length() - 1); // remove the first letter from str2

    if (head1 == head2) {return levenshtein_distance(tail1, tail2);}

    return 1 + min({levenshtein_distance(tail1, str2), levenshtein_distance(str1, tail2), levenshtein_distance(tail1, tail2)});

    // Source: https://en.wikipedia.org/wiki/Levenshtein_distance
}

bool edit_distance_within(const std::string& str1, const std::string& str2, int d) {
    return levenshtein_distance(str1, str2) <= d;
}

bool is_adjacent(const string& word1, const string& word2) {
    if (word1 == word2) {return true;} // if the words are identical, they are adjacent
    
    int length1 = word1.length();
    int length2 = word2.length();
    
    if (abs(length1 - length2) > 1) {return false;} // if the lengths differ by more than one unit, they are not adjacent

    int i = 0;
    int j = 0;
    int differences = 0;
    
    while (i < length1 && j < length2) {
        if (word1[i] != word2[j]) {
            ++differences;
            
            if (differences > 1) {return false;} // if we have more than one difference, they are not adjacent
            if (length1 >= length2) {i++;}
            if (length1 <= length2) {j++;}
        } else {
            i++;
            j++;
        }
    }

    if (i < length1) {differences += (length1 - i);};
    if (j < length2) {differences += (length2 - j);};
    
    return differences == 1; // calculate the amount of differences
}

vector<string> generate_word_ladder(const string& begin_word, const string& end_word, const set<string>& word_list) {
    if (word_list.find(end_word) == word_list.end()) {return {};} // check if the end word is the end of word_list
    if (begin_word == end_word) {return {};} // check if a ladder can be created
    
    unordered_set<string> visitedWords; // create unordered set of flags for visited words
    queue<vector<string>> ladderQueue; // first word in -> first word to explore
    
    visitedWords.insert(begin_word); // visit the initial word
    ladderQueue.push({begin_word}); // add the initial word to the queue

    while (!ladderQueue.empty()) {
        vector<string> currentLadder = ladderQueue.front(); // get the current word from the front of the queue
        string currentWord = currentLadder[currentLadder.size() - 1];
        ladderQueue.pop();

        for (const string& word: word_list) { // loop through each word that is adjacent to currentLadder
            if (visitedWords.find(word) == visitedWords.end() && is_adjacent(currentWord, word)) { // check if we have visited this word already
                visitedWords.insert(word); // set the flag

                vector<string> newLadder = currentLadder;
                newLadder.push_back(word);

                if (word == end_word) {return newLadder;}

                ladderQueue.push(newLadder); // add the next word to explore
            }
        }
    }

    return {};

    // Source: https://sites.google.com/view/ics-46-data-structures/homework-9
}

void load_words(set<string>& word_list, const string& file_name) {
    ifstream in(file_name);

    string word;

    while (in >> word) {
        transform(word.begin(), word.end(), word.begin(), [](unsigned char c) {return tolower(c);}); // convert each word to lowercase
        
        word_list.insert(word);
    }
}

void print_word_ladder(const vector<string>& ladder) {
    if (ladder.empty()) {
        cout << "No word ladder found." << endl;
        return;
    }

    cout << "Word ladder found: ";
    
    for (const string& word : ladder) {cout << word << " ";}
    
    cout << endl;
}

void verify_word_ladder() {
    #define my_assert(e) {cout << #e << ((e) ? " passed": " failed") << endl;}

    set<string> word_list;
    load_words(word_list, "src/words.txt");

    my_assert(generate_word_ladder("cat", "dog", word_list).size() == 4);
    my_assert(generate_word_ladder("marty", "curls", word_list).size() == 6);
    my_assert(generate_word_ladder("code", "data", word_list).size() == 6);
    my_assert(generate_word_ladder("work", "play", word_list).size() == 6);
    my_assert(generate_word_ladder("sleep", "awake", word_list).size() == 8);
    my_assert(generate_word_ladder("car", "cheat", word_list).size() == 4);

    // Source: https://sites.google.com/view/ics-46-data-structures/homework-9
}