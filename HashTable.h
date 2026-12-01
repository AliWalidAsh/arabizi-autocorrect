#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <vector>
using namespace std;

// what a slot in the table can be
const int EMPTY = 0;
const int USED = 1;
const int DELETED = 2;

// one slot of the table
// in the words table: key = the word, value is not used
// in the variants table: key = the skeleton, value = the preferred spelling
struct Entry
{
    string key;
    string value;
    int freq;
    int state;
};

// hash table with open addressing and linear probing
// deleting marks the slot DELETED so searches keep going past it
// grows when it gets half full
class HashTable
{
private:
    vector<Entry> table;
    int count;
    int deletedCount;
    int collisions;

    int hash(string key);
    int letterCode(char c);
    int nextPrime(int n);
    void grow();

public:
    HashTable();

    bool insert(string key, string value, int freq);
    int find(string key);          // slot number, or -1 if not there
    bool remove(string key);

    Entry getEntry(int slot);
    void setFreq(int slot, int freq);
    void setValue(int slot, string value);
    vector<Entry> getAllEntries(); // only the USED slots

    int getSize();
    int getCount();
    double getLoadFactor();
    int getCollisions();
    void getProbeStats(double& average, int& maximum);
};

#endif
