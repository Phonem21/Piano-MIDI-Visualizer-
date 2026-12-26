#include <iostream>   // cout, cin, flush
#include <iomanip>    // setw, left
#include <string>
#include <vector>
#include <set>        // pitches
#include <map>        // held
#include "RtMidi.h"
#include "chords.h"
using namespace std;

map<int, int> held;
map<int, int> sustained;
bool pedalDown = false;
int pedalValue = 0;

void redraw()
{
    set<int> pitches;
    for (auto& [note, vel] : held) pitches.insert(note);

    cout << "\033[H";                                  // top-left, no clearing

    cout << left << setw(15) << "NOTES" << setw(15) << "VELOCITY" << "CHORD" << "\033[K\n";
    cout << "-----------------------------------------   ";
    cout << (pedalDown ? "PEDAL: DOWN" : "PEDAL: UP") << " (" << pedalValue << ")" << "\033[K\n";

    if (!held.empty())
    {
        string chord = ChordName(pitches);
        bool first = true;
        for (auto& [note, vel] : held)
        {
            cout << left << setw(15) << noteName(note) << setw(15) << vel;
            if (first) cout << chord;
            cout << "\033[K\n";
            first = false;
        }
    }

    cout << "\033[J" << flush;                         // erase leftovers below
}

void onMidi(double timeStamp, vector<unsigned char>* message, void* userData)
{
    if (message->size() < 3) return;   // size check first

    int status = (int)(*message)[0];
    int data1  = (int)(*message)[1];
    int data2  = (int)(*message)[2];
   

    if (status == 144 && data2 > 0)
    {
        held[data1] = data2;
        sustained.erase(data1);
        redraw();
    }
    else if (status == 128 || (status == 144 && data2 == 0))
    {
        int velocity = held[data1];
        held.erase(data1);
        if(pedalDown) sustained[data1] = velocity;
        redraw();
    }
    else if (status == 176 && data1 == 64)
    {
        pedalValue = data2;
        pedalDown = (data2 >= 64);
        if(!pedalDown)
        {
            sustained.clear();
        }
        redraw();
    }  
}

int main() {

    RtMidiIn midiin;
    int portCount = midiin.getPortCount();
    
    for(int i=0; i<portCount; i++)
    {
        cout<<i<<" "<<midiin.getPortName(i)<<endl;
    }
    
    midiin.openPort(0);
    midiin.setCallback(&onMidi);
    redraw();
    cin.get();

    

    return 0;
}
