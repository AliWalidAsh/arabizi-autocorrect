#include "ArabiziRules.h"

bool isVowel(char c)
{
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

// replaces every "from" in word with "to"
string replaceAll(string word, string from, string to)
{
    size_t pos = word.find(from);
    while (pos != string::npos)
    {
        word.replace(pos, from.length(), to);
        pos = word.find(from, pos + to.length());
    }
    return word;
}

// small letters and digits only. digits stay because they are letters in Arabizi
string ArabiziRules::clean(string word)
{
    string result = "";
    for (int i = 0; i < (int)word.length(); i++)
    {
        char c = word[i];
        if (c >= 'A' && c <= 'Z')
            c = c - 'A' + 'a';
        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
            result += c;
    }
    return result;
}

// a number is only digits, so 2026 is a number but 3ayez is not
bool ArabiziRules::isNumber(string word)
{
    if (word == "")
        return false;
    for (int i = 0; i < (int)word.length(); i++)
    {
        if (word[i] < '0' || word[i] > '9')
            return false;
    }
    return true;
}

// the order of the steps matters, each one works on the result of the one before
string ArabiziRules::skeleton(string word)
{
    word = clean(word);

    // two letters that stand for one sound, and French spelling
    word = replaceAll(word, "ch", "sh");
    word = replaceAll(word, "kh", "5");
    word = replaceAll(word, "gh", "8");
    word = replaceAll(word, "ou", "o");

    // digits written as letters
    for (int i = 0; i < (int)word.length(); i++)
    {
        if (word[i] == '3' || word[i] == '2')
            word[i] = 'a';
        else if (word[i] == '7')
            word[i] = 'h';
    }

    // endings: fy and fi are the same, ahwah and ahwa are the same
    int n = word.length();
    if (n > 0 && word[n - 1] == 'y')
        word[n - 1] = 'i';
    if (n > 1 && word[n - 1] == 'h' && isVowel(word[n - 2]))
        word = word.substr(0, n - 1);

    // stretched letters: kteeeer -> kter
    string collapsed = "";
    for (int i = 0; i < (int)word.length(); i++)
    {
        if (collapsed == "" || collapsed[collapsed.length() - 1] != word[i])
            collapsed += word[i];
    }

    // dropped and swapped vowels: remove them all, but remember with _
    // that the word started with one, so "ana" does not become just "n"
    string result = "";
    for (int i = 0; i < (int)collapsed.length(); i++)
    {
        if (!isVowel(collapsed[i]))
            result += collapsed[i];
        else if (i == 0)
            result += '_';
    }
    return result;
}
