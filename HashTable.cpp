#include "HashTable.h"

const int START_SIZE = 101;

HashTable::HashTable()
{
    count = 0;
    deletedCount = 0;
    collisions = 0;

    Entry empty;
    empty.key = "";
    empty.value = "";
    empty.freq = 0;
    empty.state = EMPTY;
    table.resize(START_SIZE, empty);
}

// a-z are 1 to 26 and the digits 0-9 are 27 to 36
// in Arabizi the digits are letters (3 = ain, 7 = haa...) so they get their own codes
// instead of being treated like normal numbers. 0 is never used so "a" and "aa" differ
int HashTable::letterCode(char c)
{
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 1;
    if (c >= '0' && c <= '9')
        return c - '0' + 27;
    return 37;   // anything else, like the _ in the skeletons
}

// polynomial hash with base 37 because we have 36 different characters,
// so every character position changes the result.
// we take the mod every step so the number never overflows
int HashTable::hash(string key)
{
    int h = 0;
    int size = table.size();
    for (int i = 0; i < (int)key.length(); i++)
    {
        h = (h * 37 + letterCode(key[i])) % size;
    }
    return h;
}

int HashTable::nextPrime(int n)
{
    while (true)
    {
        bool prime = true;
        for (int i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
            {
                prime = false;
                break;
            }
        }
        if (prime && n > 1)
            return n;
        n++;
    }
}

bool HashTable::insert(string key, string value, int freq)
{
    if (find(key) != -1)
        return false;

    // DELETED slots count as full here, because searches still have to walk past them.
    // we grow at half full since linear probing makes long clusters after that
    if ((double)(count + deletedCount + 1) / table.size() > 0.5)
        grow();

    int size = table.size();
    int slot = hash(key);
    while (table[slot].state == USED)
    {
        collisions++;
        slot = (slot + 1) % size;
    }

    if (table[slot].state == DELETED)
        deletedCount--;

    table[slot].key = key;
    table[slot].value = value;
    table[slot].freq = freq;
    table[slot].state = USED;
    count++;
    return true;
}

int HashTable::find(string key)
{
    int size = table.size();
    int slot = hash(key);
    int tries = 0;

    // stop at an EMPTY slot, but not at a DELETED one
    while (table[slot].state != EMPTY && tries < size)
    {
        if (table[slot].state == USED && table[slot].key == key)
            return slot;
        slot = (slot + 1) % size;
        tries++;
    }
    return -1;
}

// new size is the next prime after double, then put every word back in.
// the DELETED slots are dropped here so they stop slowing down searches
void HashTable::grow()
{
    vector<Entry> old = table;

    Entry empty;
    empty.key = "";
    empty.value = "";
    empty.freq = 0;
    empty.state = EMPTY;

    table.clear();
    table.resize(nextPrime(old.size() * 2), empty);
    count = 0;
    deletedCount = 0;
    collisions = 0;

    for (int i = 0; i < (int)old.size(); i++)
    {
        if (old[i].state == USED)
            insert(old[i].key, old[i].value, old[i].freq);
    }
}

// we can't set the slot back to EMPTY, a word that was pushed past this slot
// by linear probing would not be found anymore because find() stops at EMPTY
bool HashTable::remove(string key)
{
    int slot = find(key);
    if (slot == -1)
        return false;

    table[slot].state = DELETED;
    table[slot].key = "";
    table[slot].value = "";
    table[slot].freq = 0;
    count--;
    deletedCount++;
    return true;
}

// for every word, count how many slots we look at until we find it
void HashTable::getProbeStats(double& average, int& maximum)
{
    int size = table.size();
    int total = 0;
    maximum = 0;

    for (int i = 0; i < size; i++)
    {
        if (table[i].state != USED)
            continue;

        int slot = hash(table[i].key);
        int probes = 1;
        while (slot != i)
        {
            slot = (slot + 1) % size;
            probes++;
        }
        total += probes;
        if (probes > maximum)
            maximum = probes;
    }

    if (count == 0)
        average = 0;
    else
        average = (double)total / count;
}

Entry HashTable::getEntry(int slot)
{
    return table[slot];
}

void HashTable::setFreq(int slot, int freq)
{
    table[slot].freq = freq;
}

void HashTable::setValue(int slot, string value)
{
    table[slot].value = value;
}

vector<Entry> HashTable::getAllEntries()
{
    vector<Entry> result;
    for (int i = 0; i < (int)table.size(); i++)
    {
        if (table[i].state == USED)
            result.push_back(table[i]);
    }
    return result;
}

int HashTable::getSize()
{
    return table.size();
}

int HashTable::getCount()
{
    return count;
}

double HashTable::getLoadFactor()
{
    return (double)count / table.size();
}

int HashTable::getCollisions()
{
    return collisions;
}
