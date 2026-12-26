#include <bits/stdc++.h>
using namespace std;


class MidiFile
{
    public:
    MidiFile()
    {
    }

    MidiFile(const string& sFileName)
    {
        ParseFile(sFileName);
    }

    bool ParseFile(const string& sFileName)
    {
        //open midi file
        ifstream ifs;
        ifs.open(sFileName, fstream::in | ios::binary);
        if(!ifs.is_open()) return false;

        //swap byte order
        auto Swap32 = [](uint32_t n)
        {
            return (((n >> 24) & 0xff) | ((n << 8) & 0xff0000) | ((n >> 8) & 0xff00) | ((n << 24) & 0xff000000));
        };

        auto Swap16 = [](uint16_t n)
        {
            return ((n>>8) | (n<<8));
        };
        // read nLength byte form file stream, and construct text string
        auto ReadString = [&ifs](uint32_t nLength)
        {
            string s;
            for(uint32_t i = 0; i < nLength; i++) s += ifs.get();
            return s;
        };
        auto ReadValue = [&ifs]()
        {
            uint32_t nValue = 0;
            uint8_t nByte = 0;

            //read byte
            nValue = ifs.get(); 
            //check msb(the fuck is this?)
            // if(nValue & )
        };
    }
};
