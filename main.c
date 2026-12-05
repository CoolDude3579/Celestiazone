#include "raylib.h"
#include <stdio.h>
#define SCREEN_W 1000
#define SCREEN_H 700
typedef struct {
    float x;
    float y;
    float speed ;
    float size;
} Star;
#define NUM_STARS 100
Star stars[NUM_STARS];



int main(void) {
    InitWindow(SCREEN_W,SCREEN_H,"CelestialZone");
    SetTargetFPS(60);
    for (int i = 0; i < NUM_STARS; i++) {
    stars[i].x = GetRandomValue(0, SCREEN_W);
    stars[i].y = GetRandomValue(0, SCREEN_H);
    stars[i].speed = GetRandomValue(1, 5);
    stars[i].size = stars[i].speed*0.6f;
}
for (int i=0 ;i<3;i++) {
    printf("Star %d: x=%f, y=%f, speed=%f, size=%f\n", i, stars[i].x, stars[i].y, stars[i].speed, stars[i].size);
}
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("CelestialZone", 330, 320, 50, WHITE);
        EndDrawing();


    }
    
    
    
CloseWindow();
return 0;
}
 