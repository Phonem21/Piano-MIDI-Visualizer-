#include <iostream>   // cout, cin
#include <iomanip>    // setw, left
#include <cstdlib>    // system("cls")
#include <string>
#include <vector>
#include <set>        // held
#include "RtMidi.h"
#include "chords.h"   // noteName, ChordName
using namespace std;

set<int> held;


void redraw()
{
    system("cls");                                   // clear the console (Windows)
    cout << left << setw(15) << "NOTES" << "CHORD" << endl;
    cout << "------------------------" << endl;

    if (held.empty()) return;                        // nothing held: header only

    string chord = ChordName(held);                  // safe: the set isn't empty
    bool first = true;
    for (int n : held)                               // the set is sorted, low to high
    {
        cout << left << setw(15) << noteName(n);
        if (first) cout << chord;                    // chord goes on the first row
        cout << endl;
        first = false;
    }
}


void onMidi(double timeStamp, vector<unsigned char>* message, void* userData)
{
    int status, data1, data2;

    status = (int)(*message)[0];
    data1 = (int)(*message)[1]; 
    data2 = (int)(*message)[2]; 

    if(message->size()<3) return;

    
    if(status==144 && data2>0)
    {
        held.insert(data1);
        redraw();
    }

    else if(status==128 || (status==144 && data2==0))
    {
        held.erase(data1);
        redraw();
    }
}

int main()
{
    RtMidiIn midiin;
    midiin.openPort(0);
    midiin.setCallback(&onMidi);

    redraw();
    cin.get();
    return 0;
}