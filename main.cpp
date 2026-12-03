/*
CSCE 1101 Assignment 2 - Arabizi Autocorrect
Ali Ahmad - 900241466
Malek Ahmed - 900251072

OVERVIEW
A console spell checker for Arabizi (Egyptian Arabic in Latin letters and
numbers). It checks sentences, recognises other spellings of a word, suggests
corrections, completes words and learns from use.

WHERE EACH FEATURE IS
F1 dictionary of words      data/dictionary.txt, Dictionary::load
F2 our own hash table       HashTable
F3 spelling variants        ArabiziRules::skeleton, Dictionary::lookUp
F4 check sentence / file    SpellChecker::checkSentence, checkFile
F5 suggestions              Suggester::suggest, editDistance
F6 autocomplete             Suggester::autocomplete
F7 add, delete, respell     Dictionary::addWord, deleteWord, respell,
                            increaseFreq, save
F8 menu                     Menu
Tests                       data/test_sentences.txt

HOW WE BUILT THE DICTIONARY
330 everyday words in 10 groups: greetings, people, question words, time,
verbs, feelings, uni/work, food/places, fillers and English mix-ins.
Every word starts with frequency 1. Each time a word appears in a checked
file its frequency goes up by 1, so after checking our chat exports and saving,
frequency = 1 + times used.
TODO: say who reviewed the word list and whether the chat exports were run.

VARIANT KINDS (all words with the same skeleton match)
dropped vowels       3ayz     -> 3ayez
swapped vowels       mish     -> mesh
stretched letters    kteeeer  -> ktir
digits vs letters    helw     -> 7elw,  khalas -> 5alas
French spelling      choukran -> shokran
endings              ahwah    -> ahwa
Skeleton steps: lowercase, ch->sh, kh->5, gh->8, ou->o, 3 and 2->a, 7->h,
final y->i, drop a final h after a vowel, collapse repeated letters, drop
vowels (a leading vowel becomes _).

HOW SUGGESTIONS ARE RANKED
d = the smaller edit distance, between the words or between their skeletons.
A word is kept if d <= 1, 2 or 3 for typed words of 1-4, 5-8 or 9+ letters.
score = d - 0.5 * log10(frequency + 1), lowest first, ties alphabetical.
The best 3 are shown.

HOW TO BUILD AND RUN
Qt Creator: open ArabiziAutocorrect.pro. Or: g++ -std=c++17 *.cpp -o autocorrect

KNOWN LIMITATIONS
- Different words can share a skeleton (5alas and 5ales). Only the more common
  one is offered as the preferred spelling of a variant.
- Short words have very small skeletons, so some matches and suggestions for
  them are unrelated.
- Suggestions and autocomplete look at every word in the dictionary.

AI USAGE LOG
2026-12-03, Claude (Anthropic): wrote the draft word list, the draft test sentences and the draft of this comment.
*/

#include <iostream>
#include <fstream>
#include "Dictionary.h"
#include "Menu.h"
using namespace std;

// the program can be started from the project folder or from Qt Creator's
// build folder, so we try the data folder in a few places before asking
string findDictionary()
{
    string places[3] = {"data/dictionary.txt", "../data/dictionary.txt", "../../data/dictionary.txt"};
    for (int i = 0; i < 3; i++)
    {
        ifstream test(places[i]);
        if (test.is_open())
            return places[i];
    }
    return "";
}

int main()
{
    Dictionary dict;
    string fileName = findDictionary();

    while (fileName == "" || !dict.load(fileName))
    {
        cout << "Could not find the dictionary file. Type its path (or q to quit): ";
        if (!getline(cin, fileName) || fileName == "q")
            return 0;
    }

    cout << "Loaded " << dict.getTable().getCount() << " words from " << fileName << endl;

    Menu menu(&dict, fileName);
    menu.run();

    cout << "Bye" << endl;
    return 0;
}
