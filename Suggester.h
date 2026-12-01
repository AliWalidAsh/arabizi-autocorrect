#ifndef SUGGESTER_H
#define SUGGESTER_H

#include <string>
#include <vector>
#include "Dictionary.h"
#include "ArabiziRules.h"
using namespace std;

// finds the dictionary words closest to an unknown word
// and completes a word from its first letters
class Suggester
{
private:
    ArabiziRules rules;

public:
    vector<string> suggest(Dictionary& dict, string word);         // up to 3, best first, empty if nothing is close
    vector<string> autocomplete(Dictionary& dict, string prefix);  // up to 5, most common first
    int editDistance(string a, string b);
};

#endif
