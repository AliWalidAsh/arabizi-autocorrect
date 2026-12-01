#include "Dictionary.h"
#include <iostream>
#include <fstream>

Dictionary::Dictionary()
{
    changed = false;
}

// checks that s is only digits so we don't crash on a bad line in the file
bool onlyDigits(string s)
{
    if (s.length() == 0 || s.length() > 9)   // more than 9 digits doesn't fit in an int
        return false;
    for (int i = 0; i < (int)s.length(); i++)
    {
        if (s[i] < '0' || s[i] > '9')
            return false;
    }
    return true;
}

// file format: one word per line, "word frequency", lines starting with # are comments
bool Dictionary::load(string fileName)
{
    ifstream file(fileName);
    if (!file.is_open())
        return false;

    string line;
    int lineNumber = 0;
    while (getline(file, line))
    {
        lineNumber++;
        if (line.length() > 0 && line[line.length() - 1] == '\r')
            line = line.substr(0, line.length() - 1);
        if (line.length() == 0 || line[0] == '#')
            continue;

        int space = line.find(' ');
        if (space == -1)
        {
            cout << "line " << lineNumber << " skipped (no frequency): " << line << endl;
            continue;
        }

        string word = rules.clean(line.substr(0, space));
        string number = line.substr(space + 1);
        if (word == "" || !onlyDigits(number))
        {
            cout << "line " << lineNumber << " skipped (bad format): " << line << endl;
            continue;
        }

        if (!words.insert(word, "", stoi(number)))
            cout << "line " << lineNumber << " skipped (word is there twice): " << word << endl;
    }

    file.close();
    rebuildVariants();
    changed = false;
    return true;
}

// the second table maps skeleton -> preferred spelling, so any spelling
// with the same skeleton finds the word in one hash lookup.
// if two words have the same skeleton we keep the more common one
void Dictionary::rebuildVariants()
{
    variants = HashTable();
    vector<Entry> all = words.getAllEntries();

    for (int i = 0; i < (int)all.size(); i++)
    {
        string skel = rules.skeleton(all[i].key);
        int slot = variants.find(skel);
        if (slot == -1)
        {
            variants.insert(skel, all[i].key, all[i].freq);
        }
        else if (all[i].freq > variants.getEntry(slot).freq)
        {
            variants.setValue(slot, all[i].key);
            variants.setFreq(slot, all[i].freq);
        }
    }
}

int Dictionary::lookUp(string word, string& preferred)
{
    word = rules.clean(word);
    preferred = "";

    if (words.find(word) != -1)
    {
        preferred = word;
        return CORRECT;
    }

    int slot = variants.find(rules.skeleton(word));
    if (slot != -1)
    {
        preferred = variants.getEntry(slot).value;
        return VARIANT;
    }

    return UNKNOWN;
}

vector<Entry> Dictionary::getAllWords()
{
    return words.getAllEntries();
}

HashTable& Dictionary::getTable()
{
    return words;
}

bool Dictionary::hasChanges()
{
    return changed;
}

bool Dictionary::addWord(string word, int freq)
{
    word = rules.clean(word);
    if (word == "" || rules.isNumber(word) || freq < 1)
        return false;
    if (!words.insert(word, "", freq))
        return false;

    rebuildVariants();
    changed = true;
    return true;
}

// after deleting we rebuild the variants table, because another word
// with the same skeleton might have to take the place of the deleted one
bool Dictionary::deleteWord(string word)
{
    word = rules.clean(word);
    if (!words.remove(word))
        return false;

    rebuildVariants();
    changed = true;
    return true;
}

// the frequency stays the same, only the spelling changes
bool Dictionary::respell(string oldWord, string newWord)
{
    oldWord = rules.clean(oldWord);
    newWord = rules.clean(newWord);
    if (newWord == "" || rules.isNumber(newWord))
        return false;

    int slot = words.find(oldWord);
    if (slot == -1 || words.find(newWord) != -1)
        return false;

    int freq = words.getEntry(slot).freq;
    words.remove(oldWord);
    words.insert(newWord, "", freq);

    rebuildVariants();
    changed = true;
    return true;
}

// called by the spell checker every time a word shows up in a sentence
void Dictionary::increaseFreq(string word)
{
    int slot = words.find(rules.clean(word));
    if (slot == -1)
        return;
    words.setFreq(slot, words.getEntry(slot).freq + 1);
    changed = true;
}

bool Dictionary::save(string fileName)
{
    ofstream file(fileName);
    if (!file.is_open())
        return false;

    file << "# one word per line: preferred spelling then frequency" << endl;
    file << "# lines starting with # are skipped" << endl;

    vector<Entry> all = words.getAllEntries();
    for (int i = 0; i < (int)all.size(); i++)
    {
        file << all[i].key << " " << all[i].freq << endl;
    }

    file.close();
    changed = false;
    return true;
}
