#include <iostream>   // cout, cin
#include <vector>     // the message is a vector
#include "RtMidi.h"
#include "chords.h"   // noteName
using namespace std;


void onMidi(double timeStamp, vector<unsigned char>* message, void* userData)
{
    int status, data1, data2;

    //RAW BYTE PRINTS
    for(int i=0; i < message->size(); i++)
    {
        int idk = (int)(*message)[i];
        cout<<idk<<" ";
    }
    status = (int)(*message)[0];
    data1 = (int)(*message)[1]; 
    data2 = (int)(*message)[2]; 

    if(message->size()<3) return;
    if(status==144 && data2>0) cout<<"Note On: "<<noteName(data1)<<" Velocity: "<<data2<<endl;
    else if(status==128 || (status==144 && data2==0)) cout<<"Note Off: "<<noteName(data1)<<endl;
    else if(status==176 && data1==64) cout<<"Pedal "<<data2<<endl;
}

int main()
{
    RtMidiIn midiin;
    midiin.openPort(0);
    midiin.setCallback(&onMidi);

    cin.get();
    return 0;
}