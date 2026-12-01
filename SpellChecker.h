#ifndef SPELLCHECKER_H
#define SPELLCHECKER_H

#include <string>
#include "Dictionary.h"
#include "Suggester.h"
#include "ArabiziRules.h"
using namespace std;

// checks a sentence (or every sentence in a file) word by word
// and says if each word is correct, a variant, or unknown
class SpellChecker
{
private:
    Dictionary* dict;
    Suggester suggester;
    ArabiziRules rules;

public:
    SpellChecker(Dictionary* d);

    void checkSentence(string line, bool showWords);
    void checkFile(string fileName, bool showWords);
};

#endif
