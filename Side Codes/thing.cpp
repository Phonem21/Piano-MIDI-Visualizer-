#include <bits/stdc++.h>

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


string ChordName(set<int> s)
{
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
            if(ok) return notes[root]+ c.name;
        }
    } 
    return "unknown";
}



string noteName(int n)
{
    
    int index = n%12;
    int octave = n/12-1;

    string fullnote;
    return fullnote = notes[index]+to_string(octave);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 21; i <= 108; i++) {
        cout<<i<<" "<<(i%12)<<" "<<noteName(i) << "\n";
    }
    cout<<endl;
    
    // triads
    cout << ChordName({62, 64, 69}) << endl;               // D E A          -> Dsus2
    cout << ChordName({60, 63, 66}) << endl;               // C Eb Gb        -> Cdim
    cout << ChordName({60, 67}) << endl;                   // C G (bonus)    -> C5

    // sevenths
    cout << ChordName({60, 64, 67, 70}) << endl;           // C E G Bb       -> C7
    cout << ChordName({60, 64, 67, 71}) << endl;           // C E G B        -> Cmaj7

    // sixths (6/9 types)
    cout << ChordName({60, 64, 67, 69, 74}) << endl;       // C E G A D      -> C6/9
    cout << ChordName({60, 63, 67, 69, 74}) << endl;       // C Eb G A D     -> Cm6/9

    // added notes
    cout << ChordName({60, 64, 67, 74}) << endl;           // C E G D        -> Cadd9
    cout << ChordName({60, 63, 67, 74}) << endl;           // C Eb G D       -> Cmadd9

    // ninths
    cout << ChordName({60, 64, 67, 70, 74}) << endl;       // C E G Bb D     -> C9
    cout << ChordName({60, 63, 67, 70, 74}) << endl;       // C Eb G Bb D    -> Cm9

    // altered dominants
    cout << ChordName({60, 64, 67, 70, 73}) << endl;       // C E G Bb Db    -> C7b9
    cout << ChordName({60, 64, 66, 67, 70}) << endl;       // C E F# G Bb    -> C7#11

    // elevenths and thirteenths
    cout << ChordName({60, 64, 65, 67, 70, 74}) << endl;   // C E F G Bb D   -> C11
    cout << ChordName({60, 64, 67, 69, 70, 74}) << endl<<endl;   // C E G A Bb D   -> C13

    cout << ChordName({60, 62, 67}) << endl;       // C D G    -> Csus2
    cout << ChordName({55, 60, 62}) << endl;       // G C D    -> Csus2 (should be Gsus4 once bass logic exists)
    cout << ChordName({60, 65, 67}) << endl;       // C F G    -> Fsus2 (you played Csus4)
    cout << ChordName({60, 64, 67, 69}) << endl;   // C E G A  -> Am7   (you played C6)
    cout << ChordName({60, 63, 67, 69}) << endl;   // C Eb G A -> Am7b5 (you played Cm6)
    cout << ChordName({60, 63, 66, 69}) << endl;   // C Eb Gb A -> Cdim7 (every note fits as root)
    cout << ChordName({60, 64, 68}) << endl;       // C E G#   -> Caug   (every note fits as root)

    return 0;
}

/*int isMajor(set<int> s)
{
    if(s.size()!=3) return -1;
    
    for(int root:s)
    {
        if(s.count((root+4)%12) && s.count((root+7)%12))
        {
            return root;
        }
    }
    return -1;
}*/