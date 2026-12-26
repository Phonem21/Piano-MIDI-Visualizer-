#include <iostream>   // cout
#include <string>     // getPortName returns a string
#include "RtMidi.h"
using namespace std;

int main() {

    RtMidiIn midiin;
    int portCount = midiin.getPortCount();

    for(int i=0; i<portCount; i++)
    {
        cout<<i<<" "<<midiin.getPortName(i)<<endl;
    }

    return 0;
}