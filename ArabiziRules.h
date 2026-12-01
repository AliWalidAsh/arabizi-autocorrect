#ifndef ARABIZIRULES_H
#define ARABIZIRULES_H

#include <string>
using namespace std;

// the spelling rules for Arabizi
// clean() removes capitals and punctuation
// skeleton() turns all the spellings of a word into the same key
// so 3ayez, 3ayz and aayez all give the same skeleton
class ArabiziRules
{
public:
    string clean(string word);
    bool isNumber(string word);
    string skeleton(string word);
};

#endif
