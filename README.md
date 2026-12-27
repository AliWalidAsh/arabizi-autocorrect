# Arabizi Autocorrect

A console spell checker for Arabizi, which is Egyptian Arabic typed in Latin letters and numbers. It was Assignment 2 of CSCE 1101 at AUC.

Arabizi has no official spelling, so a word is either correct (it is in the dictionary), a variant (another way of writing a dictionary word) or unknown, and then the program suggests the closest words.

```text
Type a sentence: ana 3ayz choukran khalas kteeeer
  ana: correct
  3ayz: variant of 3ayez
  choukran: variant of shokran
  khalas: variant of 5alas
  kteeeer: variant of ktir
  -> 1 correct, 4 variants, 0 unknown
```

For `mo7drra` it suggests `mo7adra`, `modeer` and `mohem`.

## What it can do

- check a sentence or a whole file
- suggest up to 3 words for an unknown one, and autocomplete
- add, delete or respell words, and save the dictionary
- rank the words you use more higher
- show statistics about the hash table

## How it works

The hash table is our own. It uses open addressing with linear probing, marks deleted slots as tombstones, keeps a prime size and grows when it gets more than half full.

To match variants, every word is reduced to a skeleton (`ch` becomes `sh`, `kh` becomes `5`, stretched letters are collapsed, vowels are dropped). Words with the same skeleton match.

Suggestions are ranked by edit distance and by how often the word is used. The dictionary has 330 everyday words.

Short words have very small skeletons, so some of their matches are unrelated.

## Build and run

Open `ArabiziAutocorrect.pro` in Qt Creator, or from the project folder:

```
g++ -std=c++17 *.cpp -o autocorrect
./autocorrect
```

Menu option 2 with `data/test_sentences.txt` checks all the test sentences.

## Who did what

Ali Ahmad: the hash table, the dictionary, the sentence and file checker, the menu, and adding, deleting and respelling words.

Malek Ahmed: the Arabizi spelling rules, the suggestions and the autocomplete.
