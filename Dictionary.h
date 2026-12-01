#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <string>
#include <vector>
#include "HashTable.h"
#include "ArabiziRules.h"
using namespace std;

// what lookUp() can return
const int CORRECT = 0;
const int VARIANT = 1;
const int UNKNOWN = 2;

// the dictionary, kept in two hash tables
// words: preferred spelling -> frequency
// variants: skeleton -> preferred spelling
// loads and saves the dictionary file
class Dictionary
{
private:
    HashTable words;
    HashTable variants;
    ArabiziRules rules;
    bool changed;

    void rebuildVariants();

public:
    Dictionary();

    bool load(string fileName);
    bool save(string fileName);

    int lookUp(string word, string& preferred);
    bool addWord(string word, int freq);
    bool deleteWord(string word);
    bool respell(string oldWord, string newWord);
    void increaseFreq(string word);

    vector<Entry> getAllWords();
    HashTable& getTable();
    bool hasChanges();
};

#endif
