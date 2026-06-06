#include "ladder.h"

void error(string word1, string word2, string msg) {
    cout << word1 << word2 << msg << endl;
}

bool edit_distance_within(const std::string& str1, const std::string& str2, int d) {
    if (str1.length() == 0) {return str2.length();}
    if (str2.length() == 0) {return str1.length();}

    char head1 = str1[0]; // extract the first letter of word1
    char head2 = str2[0]; // extract the first letter of word2
    string tail1 = str1.substr(1, str1.length() - 1); // remove the first letter from word1
    string tail2 = str2.substr(1, str2.length() - 1); // remove the first letter from word2

    if (head1 == head2) {return edit_distance_within(tail1, tail2, d);}

    return 1 + min({edit_distance_within(tail1, str2, d), edit_distance_within(str1, tail2, d), edit_distance_within(tail1, tail2, d)}) < d;

    // Source: https://en.wikipedia.org/wiki/Levenshtein_distance
}

bool is_adjacent(const string& word1, const string& word2) {

}

vector<string> generate_word_ladder(const string& begin_word, const string& end_word, const set<string>& word_list) {

}

void load_words(set<string>& word_list, const string& file_name) {

}

void print_word_ladder(const vector<string>& ladder) {
    for (const string& word: ladder) {
        cout << word << endl;
    }
}

void verify_word_ladder() {

}