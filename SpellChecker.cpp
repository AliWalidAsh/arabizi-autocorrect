#include "SpellChecker.h"
#include <iostream>
#include <fstream>

SpellChecker::SpellChecker(Dictionary* d)
{
    dict = d;
}

// we split on anything that is not a letter or a digit, not only spaces,
// so "ok,yalla" is still two words and "3ashan!!" is just 3ashan
void SpellChecker::checkSentence(string line, bool showWords)
{
    vector<string> tokens;
    string current = "";
    for (int i = 0; i < (int)line.length(); i++)
    {
        char c = line[i];
        bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
        if (letter)
            current += c;
        else if (current != "")
        {
            tokens.push_back(current);
            current = "";
        }
    }
    if (current != "")
        tokens.push_back(current);

    int correct = 0;
    int variant = 0;
    int unknown = 0;

    for (int i = 0; i < (int)tokens.size(); i++)
    {
        string word = rules.clean(tokens[i]);
        if (word == "")
            continue;

        // 2026 or 10 are numbers, not Arabizi words like 3ayez
        if (rules.isNumber(word))
        {
            if (showWords)
                cout << "  " << word << ": number, skipped" << endl;
            continue;
        }

        string preferred;
        int result = dict->lookUp(word, preferred);

        if (result == CORRECT)
        {
            correct++;
            dict->increaseFreq(word);
            if (showWords)
                cout << "  " << word << ": correct" << endl;
        }
        else if (result == VARIANT)
        {
            variant++;
            // the preferred spelling gets the point, that's the word the user meant
            dict->increaseFreq(preferred);
            if (showWords)
                cout << "  " << word << ": variant of " << preferred << endl;
        }
        else
        {
            unknown++;
            if (showWords)
            {
                vector<string> s = suggester.suggest(*dict, word);
                cout << "  " << word << ": unknown, ";
                if (s.size() == 0)
                {
                    cout << "no close word in the dictionary" << endl;
                }
                else
                {
                    cout << "did you mean ";
                    for (int j = 0; j < (int)s.size(); j++)
                    {
                        if (j > 0)
                            cout << ", ";
                        cout << s[j];
                    }
                    cout << "?" << endl;
                }
            }
        }
    }

    cout << "  -> " << correct << " correct, " << variant << " variants, " << unknown << " unknown" << endl;
}

// every non-empty line of the file is one sentence
void SpellChecker::checkFile(string fileName, bool showWords)
{
    ifstream file(fileName);
    if (!file.is_open())
    {
        cout << "Could not open " << fileName << endl;
        return;
    }

    string line;
    int number = 0;
    while (getline(file, line))
    {
        if (line.length() > 0 && line[line.length() - 1] == '\r')
            line = line.substr(0, line.length() - 1);
        if (line == "" || line[0] == '#')
            continue;

        number++;
        cout << "Sentence " << number << ": " << line << endl;
        checkSentence(line, showWords);
        cout << endl;
    }
    file.close();

    if (number == 0)
        cout << "The file has no sentences" << endl;
}
