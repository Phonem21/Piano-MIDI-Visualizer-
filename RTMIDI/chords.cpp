#include <bits/stdc++.h>
#include "chords.h"
using namespace std;

string notes[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
struct Chord
{
    string name;
    string fullName;
    vector<int> offset;
};

vector<Chord> chordNames =
{
    // triads
    {"",       "major",               {4, 7}},
    {"m",      "minor",               {3, 7}},
    {"sus2",   "suspended 2nd",       {2, 7}},
    {"sus4",   "suspended 4th",       {5, 7}},
    {"dim",    "diminished",          {3, 6}},
    {"aug",    "augmented",           {4, 8}},
    {"5",      "power chord",         {7}},

    // sevenths
    {"7",      "dominant 7",          {4, 7, 10}},
    {"maj7",   "major 7",             {4, 7, 11}},
    {"m7",     "minor 7",             {3, 7, 10}},
    {"mMaj7",  "minor-major 7",       {3, 7, 11}},
    {"dim7",   "diminished 7",        {3, 6, 9}},
    {"m7b5",   "half-diminished 7",   {3, 6, 10}},
    {"7sus4",  "dominant 7 sus4",     {5, 7, 10}},
    {"7#5",    "augmented 7",         {4, 8, 10}},
    {"7b5",    "dominant 7b5",        {4, 6, 10}},
    {"maj7b5", "major 7b5",           {4, 6, 11}},
    {"maj7#5", "major 7#5",           {4, 8, 11}},

    // sixths
    {"6",      "major 6",             {4, 7, 9}},
    {"m6",     "minor 6",             {3, 7, 9}},
    {"6/9",    "major 6/9",           {2, 4, 7, 9}},
    {"m6/9",   "minor 6/9",           {2, 3, 7, 9}},

    // added notes
    {"add9",   "add 9",               {2, 4, 7}},
    {"madd9",  "minor add 9",         {2, 3, 7}},
    {"add11",  "add 11",              {4, 5, 7}},

    // ninths
    {"9",      "dominant 9",          {2, 4, 7, 10}},
    {"maj9",   "major 9",             {2, 4, 7, 11}},
    {"m9",     "minor 9",             {2, 3, 7, 10}},
    {"mMaj9",  "minor-major 9",       {2, 3, 7, 11}},
    {"9sus4",  "dominant 9 sus4",     {2, 5, 7, 10}},

    // altered dominants
    {"7b9",    "dominant 7b9",        {1, 4, 7, 10}},
    {"7#9",    "dominant 7#9",        {3, 4, 7, 10}},
    {"7#11",   "dominant 7#11",       {4, 6, 7, 10}},
    {"maj7#11","major 7#11",          {4, 6, 7, 11}},

    // elevenths and thirteenths
    {"11",     "dominant 11",         {2, 4, 5, 7, 10}},
    {"m11",    "minor 11",            {2, 3, 5, 7, 10}},
    {"13",     "dominant 13",         {2, 4, 7, 9, 10}},
    {"maj13",  "major 13",            {2, 4, 7, 9, 11}},
    {"m13",    "minor 13",            {2, 3, 7, 9, 10}}
};

string noteName(int n)
{
    
    int index = n%12;
    int octave = n/12-1;

    string fullnote;
    return fullnote = notes[index]+to_string(octave);
}


string ChordName(set<int> s)
{
    
    if (s.empty()) return ""; //to use in ui.cpp

    int bass = *s.begin() %12;
    string fallback = "";    //used in ui

    set<int> coordinates;
    for(int coord: s)
    {
        coordinates.insert(coord%12);
    }
    for(const Chord& c : chordNames)
    {
        if(coordinates.size()!=c.offset.size()+1) continue;

        for(int root:coordinates)
        {
            bool ok = true;
            for(int o: c.offset)
            {
                if(coordinates.count((root+o)%12)==0)
                {
                    ok = false;
                } 
            }
            if(ok && root==bass) return notes[root] + c.name;
            else if(ok && fallback =="") fallback= notes[root]+c.name;
        }
    } 
    if(fallback!="") return fallback; else return "unknown";
}
