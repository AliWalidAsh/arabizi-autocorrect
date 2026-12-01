#include "Menu.h"
#include <iostream>

Menu::Menu(Dictionary* d, string file) : checker(d)
{
    dict = d;
    fileName = file;
    inputClosed = false;
}

// if cin is closed (ctrl+z or the end of a piped file) getline fails forever,
// so we remember it and the menu stops instead of looping
string Menu::readLine(string message)
{
    cout << message;
    string line;
    if (!getline(cin, line))
    {
        inputClosed = true;
        return "";
    }
    if (line.length() > 0 && line[line.length() - 1] == '\r')
        line = line.substr(0, line.length() - 1);
    return line;
}

// reads a whole line and only accepts digits, so "abc" or "3 4" can't break cin
// returns -1 if it is not a number
int Menu::readNumber(string message)
{
    string line = readLine(message);

    // remove spaces at the start and end
    while (line.length() > 0 && line[0] == ' ')
        line = line.substr(1);
    while (line.length() > 0 && line[line.length() - 1] == ' ')
        line = line.substr(0, line.length() - 1);

    if (line.length() == 0 || line.length() > 6)
        return -1;
    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] < '0' || line[i] > '9')
            return -1;
    }
    return stoi(line);
}

void Menu::printMenu()
{
    cout << endl;
    cout << "===== Arabizi Autocorrect =====" << endl;
    cout << "1. Check a sentence" << endl;
    cout << "2. Check every sentence in a file" << endl;
    cout << "3. Suggestions for a word" << endl;
    cout << "4. Autocomplete" << endl;
    cout << "5. Add a word" << endl;
    cout << "6. Delete a word" << endl;
    cout << "7. Change the preferred spelling of a word" << endl;
    cout << "8. Hash table statistics" << endl;
    cout << "9. Save the dictionary" << endl;
    cout << "0. Exit" << endl;
}

void Menu::showStats()
{
    HashTable& table = dict->getTable();
    double average;
    int maximum;
    table.getProbeStats(average, maximum);

    cout << "Words:            " << table.getCount() << endl;
    cout << "Table size:       " << table.getSize() << endl;
    cout << "Load factor:      " << table.getLoadFactor() << endl;
    cout << "Total collisions: " << table.getCollisions() << endl;
    cout << "Average probes:   " << average << endl;
    cout << "Maximum probes:   " << maximum << endl;
}

void Menu::askToSave()
{
    if (!dict->hasChanges() || inputClosed)
        return;

    string answer = readLine("You have changes that are not saved. Save them? (y/n): ");
    if (answer == "y" || answer == "Y")
    {
        if (dict->save(fileName))
            cout << "Saved to " << fileName << endl;
        else
            cout << "Could not save to " << fileName << endl;
    }
}

void Menu::run()
{
    while (!inputClosed)
    {
        printMenu();
        int choice = readNumber("Choose: ");
        if (inputClosed)
            break;

        if (choice == 0)
        {
            askToSave();
            break;
        }
        else if (choice == 1)
        {
            string line = readLine("Type a sentence: ");
            if (line == "")
                cout << "Nothing to check" << endl;
            else
                checker.checkSentence(line, true);
        }
        else if (choice == 2)
        {
            string path = readLine("File name (for example data/test_sentences.txt): ");
            if (path == "")
                cout << "No file name given" << endl;
            else
                checker.checkFile(path, true);
        }
        else if (choice == 3)
        {
            string word = readLine("Word: ");
            vector<string> s = suggester.suggest(*dict, word);
            if (s.size() == 0)
                cout << "No dictionary word is close to " << word << endl;
            for (int i = 0; i < (int)s.size(); i++)
                cout << i + 1 << ". " << s[i] << endl;
        }
        else if (choice == 4)
        {
            string start = readLine("Type the start of a word (2 letters or more): ");
            if (start.length() < 2)
            {
                cout << "Please type at least 2 letters" << endl;
            }
            else
            {
                vector<string> words = suggester.autocomplete(*dict, start);
                if (words.size() == 0)
                    cout << "No word starts with " << start << endl;
                for (int i = 0; i < (int)words.size(); i++)
                    cout << i + 1 << ". " << words[i] << endl;
            }
        }
        else if (choice == 5)
        {
            string word = readLine("New word: ");
            int freq = readNumber("Frequency (1 or more): ");
            if (freq < 1)
                cout << "The frequency has to be a number of 1 or more" << endl;
            else if (dict->addWord(word, freq))
                cout << "Added" << endl;
            else
                cout << "Could not add it (empty, only digits, or already in the dictionary)" << endl;
        }
        else if (choice == 6)
        {
            string word = readLine("Word to delete: ");
            if (dict->deleteWord(word))
                cout << "Deleted" << endl;
            else
                cout << word << " is not in the dictionary" << endl;
        }
        else if (choice == 7)
        {
            string oldWord = readLine("Word now: ");
            string newWord = readLine("New preferred spelling: ");
            if (dict->respell(oldWord, newWord))
                cout << "Changed " << oldWord << " to " << newWord << endl;
            else
                cout << "Could not change it (the old word is not there or the new one already is)" << endl;
        }
        else if (choice == 8)
        {
            showStats();
        }
        else if (choice == 9)
        {
            if (dict->save(fileName))
                cout << "Saved to " << fileName << endl;
            else
                cout << "Could not save to " << fileName << endl;
        }
        else
        {
            cout << "Please choose a number from 0 to 9" << endl;
        }
    }
}
