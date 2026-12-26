#include <bits/stdc++.h>
using namespace std;
#include "raylib.h"
#include "chords.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    InitWindow(1000, 500, "Piano");
    SetTargetFPS(60);
    int x=100, y=100;
    
    set<int> held = {60, 64, 67};
    
    while (!WindowShouldClose()) {
        if(IsKeyDown(KEY_RIGHT))
        {
            x+=5;
        }
        if(IsKeyDown(KEY_LEFT))
        {
            x-=5;
        }
        if(IsKeyDown(KEY_UP))
        {
            y-=5;
        }
        if(IsKeyDown(KEY_DOWN))
        {
            y+=5;
        }
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x > 950) x = 950;
        if (y > 450) y = 450;
        DrawRectangle(x, y, 50, 50, RED);
        BeginDrawing();
        ClearBackground(BLACK);

        DrawText(ChordName(held).c_str(), 20, 300, 40, WHITE);
       
        EndDrawing();
    }


    CloseWindow();


    return 0;
};