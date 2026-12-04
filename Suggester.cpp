#include "Suggester.h"
#include <algorithm>
#include <cmath>

// a word and its score, used for sorting the suggestions
struct Candidate
{
    string word;
    double score;
};

// lowest score first, alphabetical if equal so the output is always the same
bool betterCandidate(const Candidate& a, const Candidate& b)
{
    if (a.score != b.score)
        return a.score < b.score;
    return a.word < b.word;
}

// most common first, alphabetical if equal
bool moreCommon(const Entry& a, const Entry& b)
{
    if (a.freq != b.freq)
        return a.freq > b.freq;
    return a.key < b.key;
}

// d[i][j] is the distance between the first i letters of a and the first j of b
int Suggester::editDistance(string a, string b)
{
    int n = a.length();
    int m = b.length();
    vector<vector<int>> d(n + 1, vector<int>(m + 1, 0));

    for (int i = 0; i <= n; i++)
        d[i][0] = i;
    for (int j = 0; j <= m; j++)
        d[0][j] = j;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            d[i][j] = min(min(d[i - 1][j] + 1, d[i][j - 1] + 1), d[i - 1][j - 1] + cost);
        }
    }
    return d[n][m];
}

vector<string> Suggester::suggest(Dictionary& dict, string word)
{
    vector<string> result;
    word = rules.clean(word);
    if (word == "" || rules.isNumber(word))
        return result;

    // longer words are allowed more mistakes
    int limit = 3;
    if (word.length() <= 4)
        limit = 1;
    else if (word.length() <= 8)
        limit = 2;

    string skel = rules.skeleton(word);
    vector<Entry> all = dict.getAllWords();
    vector<Candidate> found;

    // a skeleton of 3 letters or less is only a few consonants, so 2 changes
    // there make a different word (zzzzqj -> zqj was matching quiz -> qz)
    int skelLimit = limit;
    if (skel.length() <= 3)
        skelLimit = 1;

    for (int i = 0; i < (int)all.size(); i++)
    {
        // comparing the skeletons too forgives differences in spelling style
        int distance = editDistance(word, all[i].key);
        int skelDistance = editDistance(skel, rules.skeleton(all[i].key));
        if (skelDistance <= skelLimit && skelDistance < distance)
            distance = skelDistance;
        if (distance > limit)
            continue;

        // log so a common word gets a bonus but can't beat a much closer one easily
        Candidate c;
        c.word = all[i].key;
        c.score = distance - 0.5 * log10(all[i].freq + 1.0);
        found.push_back(c);
    }

    sort(found.begin(), found.end(), betterCandidate);
    for (int i = 0; i < (int)found.size() && i < 3; i++)
        result.push_back(found[i].word);
    return result;
}

vector<string> Suggester::autocomplete(Dictionary& dict, string prefix)
{
    vector<string> result;
    prefix = rules.clean(prefix);
    if (prefix.length() < 2)   // checked after cleaning, "a!" is only one letter
        return result;

    // a hash table has no order, so we have to look at every word
    vector<Entry> all = dict.getAllWords();
    vector<Entry> matches;
    for (int i = 0; i < (int)all.size(); i++)
    {
        if (all[i].key.compare(0, prefix.length(), prefix) == 0)
            matches.push_back(all[i]);
    }

    sort(matches.begin(), matches.end(), moreCommon);
    for (int i = 0; i < (int)matches.size() && i < 5; i++)
        result.push_back(matches[i].key);
    return result;
}
