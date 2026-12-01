#ifndef MENU_H
#define MENU_H

#include <string>
#include "Dictionary.h"
#include "SpellChecker.h"
#include "Suggester.h"
using namespace std;

// the text menu, reads the user's input safely and calls the other classes
class Menu
{
private:
    Dictionary* dict;
    SpellChecker checker;
    Suggester suggester;
    string fileName;
    bool inputClosed;

    string readLine(string message);
    int readNumber(string message);
    void printMenu();
    void showStats();
    void askToSave();

public:
    Menu(Dictionary* d, string file);

    void run();
};

#endif
