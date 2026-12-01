/*
CSCE 1101 Assignment 2 - Arabizi Autocorrect
Ali Ahmad - 900241466
Malek Ahmed - 900251072

(overview, feature map, dictionary method, variants, ranking,
how to build and run, limitations and AI usage log go here)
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
