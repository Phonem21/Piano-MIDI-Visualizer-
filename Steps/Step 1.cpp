#include <iostream> 
#include <string> 
using namespace std;

string noteName(int c)
{
    string notes[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

    int index=c%12;
    int octave=c/12-1;

    string fullnote;
    return fullnote=notes[index]+to_string(octave);
}


int main() {

    for(int i=21;i<=108;i++)
    {
        cout<<i<<" "<<noteName(i)<<endl;
    }

    return 0;
}