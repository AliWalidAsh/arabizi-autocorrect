/*
CSCE 1101 Assignment 2 - Arabizi Autocorrect
Ali Ahmad - 900241466
Malek Ahmed - 900251072

OVERVIEW
A console spell checker for Arabizi (Egyptian Arabic in Latin letters and
numbers). It checks sentences, recognises other spellings of a word, suggests
corrections, completes words and learns from use. Since Arabizi has no official
spelling, a word is either correct (it is in the dictionary), a variant (another
way of writing a dictionary word, so we show the preferred spelling), or unknown
(we suggest the closest words).

How the parts work together:
- HashTable is our own hash table (open addressing). It stores word -> frequency.
- Dictionary loads data/dictionary.txt into a HashTable, and keeps a second
  HashTable that maps a word's skeleton to its preferred spelling.
- ArabiziRules cleans a word and turns it into its skeleton (see variants below).
- SpellChecker splits a sentence into words and asks the Dictionary about each one.
- Suggester ranks close words for unknown words and does autocomplete.
- Menu is the console menu, main finds the dictionary file and starts the menu.

WHERE EACH FEATURE IS
F1 dictionary of words      data/dictionary.txt, Dictionary::load, Dictionary::save
F2 our own hash table       HashTable: hash, insert, find, remove (tombstones),
                            grow, getProbeStats, getLoadFactor, getCollisions
F3 spelling variants        ArabiziRules::skeleton, Dictionary::rebuildVariants,
                            Dictionary::lookUp
F4 check sentence / file    SpellChecker::checkSentence, checkFile
F5 suggestions              Suggester::suggest, editDistance
F6 autocomplete             Suggester::autocomplete
F7 add, delete, respell     Dictionary::addWord, deleteWord, respell,
                            increaseFreq, save
F8 menu                     Menu::run, readLine, readNumber, main
Tests                       data/test_sentences.txt

OUR HASH TABLE
h = (h * 37 + code(c)) mod size, where a-z = 1-26 and 0-9 = 27-36. Digits get
their own codes because in Arabizi 3, 7, 2 and 5 are letters. The size is always
prime (starts at 101), so the *37 spreads the words over all the slots.
Collisions use linear probing. Deleting a word only marks its slot as DELETED
(a tombstone), because if we emptied it a search for a word placed after it
would stop early and miss it. When (used + deleted) / size goes over 0.5 the
table grows to the next prime after 2 * size and everything is inserted again,
which also throws the tombstones away. We picked 0.5 because with linear
probing the filled slots join into long runs, and past half full the number
of probes goes up fast. Tombstones are counted too because a search has to
walk over them like over a used slot. Menu option 8 shows the load factor, the
collisions and the average and longest probe.

HOW WE BUILT THE DICTIONARY
330 everyday words in 10 groups: greetings, people, question words, time,
verbs, feelings, uni/work, food/places, fillers and English mix-ins.
File format: one word per line, "word frequency". Lines starting with # are
comments (we use them to name the groups).
The starting frequency of each word is our own rating from 1 to 10 of how
often we see it in our chats:
10  in almost every message (ana, el, ya, w, mesh, 3ayez, keda, bas, ok)
 9  in most conversations (eh, leh, fein, tamam, la2, bokra, yalla, 5alas)
 8  several times a day (ezayak, 7elw, awy, ktir, akol, sa3a, exam, link)
 7  every day (ashoof, ta3ban, sa3b, mo7adra, deadline, uber, delivery)
 5  sometimes (the default for anything we didn't place higher or lower)
 3  not often (days of the week, family words, most foods and places)
 2  rare (el5eer, teslam, bashmohandes, zamalek, terminal, moratab)
After that, every time a word appears in a checked
sentence its frequency goes up by 1 (F7), so the numbers move towards how
the user really writes.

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
If the typed word's skeleton has 3 letters or less, the skeleton distance only
counts when it is 0 or 1, because 2 changes in 3 consonants is a different word.
If no word is kept we print "no close word in the dictionary".
score = d - 0.5 * log10(frequency + 1), lowest first, ties alphabetical.
The best 3 are shown.

HOW TO BUILD AND RUN
Qt Creator: open ArabiziAutocorrect.pro, build and run.
Or from the project folder:  g++ -std=c++17 *.cpp -o autocorrect  then  ./autocorrect
The program looks for data/dictionary.txt in the project folder and in the two
folders above (Qt Creator runs it from a build folder). If it can't find it,
it asks for the path. Menu option 2 with data/test_sentences.txt checks all
the test sentences.

KNOWN LIMITATIONS
- Different words can share a skeleton (5alas and 5ales). Only the more common
  one is offered as the preferred spelling of a variant.
- Short words have very small skeletons, so some matches and suggestions for
  them are unrelated.
- Suggestions and autocomplete look at every word in the dictionary.
- Words are split on anything that is not a letter or a digit, so "msh-3ayez"
  is checked as two words.
- Numbers (only digits) are skipped, so a typo made only of digits is not caught.
- Learning only raises frequencies, it never lowers them.

AI USAGE LOG
2026-12-03, Claude (Anthropic): wrote the draft word list, the draft test sentences and the draft of this comment.
Word list chat (separate thread, as the brief asks):
https://claude.ai/share/82248f54-c6ce-43c7-bdd5-dc879061809c

ChatGPT (free, aliwalid@aucegypt.edu), one thread:
https://chatgpt.com/share/6b0fec8b-a4e4-83ea-a06d-6f9bf97e40bf
1. Asked why a delete with linear probing can't just set the slot back to
   empty. Used: the tombstone idea, a search skips DELETED slots and stops at
   EMPTY ones, and insert can reuse a DELETED slot. Changed: we already had the
   EMPTY/USED/DELETED states, wrote remove() ourselves, and we also count the
   DELETED slots in the grow check.
2. Asked the simplest way to split a "word number" line read with getline, and
   what happens if the number is not a number. Used: checking for an empty line
   before line[0] == '#', and its warning that stringstream accepts "40abc".
   Changed: we didn't use stringstream, we split at the first space with
   find/substr and wrote onlyDigits() so "40abc" and huge numbers are rejected
   and the line is skipped with a message.
3. Asked why cin >> choice loops forever when you type "abc" in the menu.
   Used: the explanation (the stream fails and the bad text stays in the
   buffer). Changed: we didn't use clear()/ignore(), Menu::readLine() reads the
   whole line with getline and Menu::readNumber() accepts digits only, and the
   menu stops if getline fails (end of input) because clear()/ignore() would
   still loop forever there.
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
