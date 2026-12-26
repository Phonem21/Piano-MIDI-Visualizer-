#include <bits/stdc++.h>
using namespace std;
#include "raylib.h"
#include "chords.h"
#include "RtMidi.h"

map<int, int> held;
map<int, float> sustained;
int pedal = 0;
mutex mtx;

double noteFreq(double note)
{
    double noteFrequency = 440 * pow(2, (note - 69) / 12.0);
    return noteFrequency;
}

bool isBlack(int note) {
    int p = note % 12;
    return p == 1 || p == 3 || p == 6 || p == 8 || p == 10;
}

short toneSample(double freq, int i, int count)
{
    double envelope = 1.0 - (double)i / count;
    return (short)(8000 * sin(2 * PI * freq * i / 44100.0))*envelope;
}

void onMidi(double timeStamp, vector<unsigned char>* message, void* userData)
{
    int status, data1, data2;

    //RAW BYTE PRINTS
    for(int i=0; i < message->size(); i++)
    {
        int idk = (int)(*message)[i];
        cout<<idk<<" ";
    }
    if(message->size()<3) return;
    lock_guard<mutex> lock(mtx);

    status = (int)(*message)[0];
    data1 = (int)(*message)[1]; 
    data2 = (int)(*message)[2]; 

    if (status == 144 && data2 > 0)
    {
        held[data1] = data2;
        sustained.erase(data1);
    }
    else if (status == 128 || (status == 144 && data2 == 0))
    {
        int velocity = held[data1];
        held.erase(data1);
        if(pedal>=64) sustained[data1] = velocity;
    }
    else if (status == 176 && data1 == 64)
    {
        pedal = data2;
        if (pedal<64) sustained.clear();
    }  
}

Sound makeTone(double freq)
{
    int count = 44100*1.5;
    vector<short> compact(count);
    for(int i = 0; i<count; i++)
    {
        compact[i] = toneSample(freq, i, count);
    }
    Wave wave = {0};
    wave.frameCount = count;          // how many samples: 44100 * 2
    wave.sampleRate = 44100;          // samples per second
    wave.sampleSize = 16;             // bits per sample (a short = 16 bits)
    wave.channels   = 1;              // 1 = mono
    wave.data       = compact.data(); // pointer to your vector's numbers

    Sound s = LoadSoundFromWave(wave);
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    RtMidiIn midiin;
    int portCount = midiin.getPortCount();

    if(midiin.getPortCount()>0)
    {
        midiin.openPort(0);
        midiin.setCallback(&onMidi);
    }

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1100, 500, "Piano");
    InitAudioDevice();
    SetTargetFPS(60);
    

    set<int> prevPitches;

    int baseNotes[] = {60, 62, 64, 65, 67, 69, 71, 61, 63, 66, 68, 70};
    int keys[]      = {KEY_D, KEY_F, KEY_G, KEY_H, KEY_J, KEY_K, KEY_L, KEY_R, KEY_T, KEY_U, KEY_I, KEY_O};
    int notes[]     = {60,    62,    64,    65,    67,    69,    71,    61,    63,    66,    68,    70   };

    int firstNote = 21, lastNote = 108;      //c4-b4 -> a0-c8
    int left = 30, top = 100;
    int keyW = 20, keyH = 150;
    int blackW = keyW * 6 / 10, blackH = keyH * 6 / 10;
    int octave = 4;
    int velocity = 80;
    double lastChangeTime = 0; 

    vector<Sound> noteSounds(128);
    for(int i=0; i<128; i++)
    {
        noteSounds[i] = makeTone(noteFreq(i));
    }
    
    string displayedChords = "";
    string pedalText = "";
    Color blackHeld = {200, 20, 40, 255};

    Sound beep = makeTone(440);

    while (!WindowShouldClose()) {

        keyW = (GetScreenWidth() - 2 * left) / 52;
        blackW = keyW * 6 / 10;
        
        set<int> dead;
        
        map<int, int> localHeld;
        map<int, float> localSustained;
        int localPedal;
        {
            lock_guard<mutex> lock(mtx);
            for (auto& [note, vel] : sustained)
            {
                float dt = GetFrameTime();
                vel -= 25.0f * dt;
                if(vel <= 0.00f) dead.insert(note);
            }
            localHeld = held;
            for (int n : dead) sustained.erase(n);
            localSustained = sustained;
            localPedal = pedal;
        }
        
        if (IsKeyPressed(KEY_SPACE)) 
        {
            lock_guard<mutex> lock(mtx);
            pedal = 127;
        }
        if (IsKeyReleased(KEY_SPACE)) {
            lock_guard<mutex> lock(mtx);
            pedal = 0;
            sustained.clear();
        }
        if(localPedal>=64) pedalText = "DOWN"; else pedalText= "UP";
        // if (IsKeyPressed(KEY_A)) PlaySound(beep); -> for testing

        for (int i = 0; i < 12; i++) 
        {
            if (IsKeyPressed(keys[i]))
            {
                SetSoundVolume(noteSounds[notes[i]], velocity / 127.0f);
                PlaySound(noteSounds[notes[i]]);
                lock_guard<mutex> lock(mtx);
                held[notes[i]] = velocity; 
                sustained.erase(notes[i]);
            }
            if(IsKeyReleased(keys[i]))
            {
                lock_guard<mutex> lock(mtx);
                if(pedal>=64) sustained[notes[i]] = held[notes[i]];
                
                held.erase(notes[i]);
            }
        }
    

        bool shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

        int k=GetKeyPressed();
        while (k > 0)
        {
            if(shift && k >= KEY_ZERO && k <= KEY_EIGHT)
            {
                octave =k-KEY_ZERO;
                for (int i = 0; i < 12; i++) notes[i] = baseNotes[i] + 12 * (octave - 4);
                lock_guard<mutex> lock(mtx);
                held.clear();
                sustained.clear();
            }
            k = GetKeyPressed();
        }


        
        string down;
        for(int key =32; key<=127;key++)
        {   
            if(IsKeyDown(key)) down+=(char)key;
        }

        if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) down += " [SHIFT]";

        BeginDrawing();
        ClearBackground(BLUE);

        set<int> pitches;
        for (auto& [note, vel] : localHeld)      pitches.insert(note);
        for (auto& [note, vel] : localSustained) pitches.insert(note);

        if(pitches.empty()) displayedChords = "";
        if(pitches != prevPitches)
        {
            prevPitches = pitches;
            lastChangeTime = GetTime();
        }

        if(GetTime() - lastChangeTime>=0.04) displayedChords = ChordName(pitches);

        DrawText(down.c_str(), 600, 20, 40, WHITE);
        DrawText(displayedChords.c_str(), 20, 300, 40, WHITE);
        DrawText(pedalText.c_str(), 80, 20, 40, WHITE);
        DrawText(to_string(localPedal).c_str(), 20, 20, 30, WHITE);
        DrawText(("Current octave: " + to_string(octave)).c_str(), 20, 60, 30, WHITE);

        DrawRectangle(250, 25, 127, 20, DARKBLUE);  
        DrawRectangle(250, 25, localPedal, 20, WHITE);      

        int row = 0;
        for (auto& [note, vel] : localHeld) {
            string line = noteName(note) + "  " + to_string(vel);
            DrawText(line.c_str(), 20, 340 + row * 30, 24, WHITE);
            row++;
        }

        int whiteIndex = 0;
        for (int note = firstNote; note <= lastNote; note++) {
            if (isBlack(note)) continue;
            int x = left + whiteIndex * keyW;
            DrawRectangle(x, top, keyW - 2, keyH, WHITE);
            if (localHeld.count(note))
                DrawRectangle(x, top, keyW - 2, keyH, Fade(RED, localHeld[note] / 127.0f));
            if(localSustained.count(note))
                DrawRectangle(x, top, keyW - 2, keyH, Fade(BLUE, localSustained[note] / 127.0f));
            if(note%12==0)
                DrawText(noteName(note).c_str(), x + 2, top + keyH - 16, 10, BLACK);
            whiteIndex++;
        }

        whiteIndex = 0;
        for (int note = firstNote; note <= lastNote; note++) {
            if (!isBlack(note)) { whiteIndex++; continue; }
            int x = left + whiteIndex * keyW - blackW / 2;
            DrawRectangle(x, top, blackW, blackH, BLACK);
            if (localHeld.count(note))
                DrawRectangle(x, top, blackW, blackH, Fade(blackHeld, localHeld[note] / 127.0f));
            if(localSustained.count(note))
                DrawRectangle(x, top, blackW, blackH, Fade(BLUE, localSustained[note] / 127.0f));
        }

        
        EndDrawing();
    }

    UnloadSound(beep);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}