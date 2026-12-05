#include "raylib.h"
#include <stdio.h>
#include <math.h>
#define SCREEN_W 1000
#define SCREEN_H 700
typedef struct {
    float x;
    float y;
    float speed ;
    float size;
    Color colour;
} Star;
#define NUM_STARS 100
Star stars[NUM_STARS];
Color starColors[12] = {WHITE, LIGHTGRAY, GRAY, DARKGRAY, BLACK, GOLD,  SKYBLUE, RED,  BLUE, ORANGE, YELLOW, DARKBLUE };
typedef enum { PLANET_PLAIN, PLANET_STRIPED, PLANET_RINGED} PlanetType;
typedef struct {
    float x;
    float y;
    float radius;
    float speed;
    PlanetType type;
    Color colour;
} Planet;
#define NUM_PLANETS 3
Planet planets[NUM_PLANETS] = {
    { 200, 100, 30, 0.3f, PLANET_PLAIN, (Color){ 190,  80,  60, 255 } },
    { 500, 300, 50, 0.2f, PLANET_STRIPED, (Color){ 215, 170, 120, 255 }},
    { 800, 200, 40, 0.25f, PLANET_RINGED, (Color){ 230, 205, 150, 255 } }
};

typedef enum { SCREEN_TITLE, SCREEN_FLYING, SCREEN_QUESTION,SCREEN_RESULT, SCREEN_GAMEOVER, SCREEN_WIN, } Screen;
Screen current = SCREEN_TITLE;
float flyTime = 0;
void drawStripedPlanet(Planet p)
{ 
    Color dark = ColorBrightness(p.colour,-0.3f);
    for (int dy = -(int)p.radius; dy <(int)p.radius;dy++) {
        float halfWidth = sqrtf(p.radius * p.radius - dy * dy);
        int band = (int)((dy+p.radius)/(p.radius/3.0f));
        Color c = (band%2 ==0) ? p.colour : dark;
        DrawRectangle((int)(p.x - halfWidth), (int)(p.y + dy), (int)(halfWidth * 2), 1, c);
    }
}
void drawRing(Planet p) {
    for (int k = 0; k <3;k++) {
        DrawEllipseLines((int)p.x, (int)p.y, p.radius*1.8f + k*2, p.radius*0.45f + k ,  LIGHTGRAY);
    }
}
void drawRingedPlanet(Planet p) {
    drawRing(p);
    DrawCircle((int)p.x, (int)p.y, p.radius, p.colour);
    BeginScissorMode((int)(p.x - p.radius*2), (int)p.y, (int)(p.radius * 4), (int)(p.radius ));
    drawRing(p);
    EndScissorMode();
}
 void drawDashboard() {
        DrawText(TextFormat("SCORE: %d", 0), 40, 600, 28, GREEN);              // placeholder score
        DrawText(TextFormat("ANGER SCORE: %d", 0), 675, 600, 28, RED);              // space diety anger score
        DrawText(TextFormat("Time: %1.f",30.0f ), 40, 640, 28, YELLOW);        // time counter for each question
        
    }
    void updateScene(void) { 
        for (int i = 0; i < NUM_STARS; i++) {
            stars[i].y += stars[i].speed;
            if (stars[i].y > SCREEN_H) {
                stars[i].y = 0;
                stars[i].x = GetRandomValue(0, SCREEN_W);
            }
        }

        for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].y += planets[i].speed;
        if (planets[i].y - planets[i].radius * 2 > SCREEN_H) {
        planets[i].y = -planets[i].radius * 2;
        planets[i].x = GetRandomValue(100, SCREEN_W - 100);
        }
    }
        }
     void drawScene(void) {
        for (int i = 0; i < NUM_STARS; i++) {
            DrawCircle((int)stars[i].x, (int)stars[i].y, stars[i].size, stars[i].colour);
        }
        for (int i = 0; i < NUM_PLANETS; i++) {
        switch (planets[i].type) {
        case PLANET_PLAIN:
            DrawCircle((int)planets[i].x, (int)planets[i].y, planets[i].radius, planets[i].colour);
            break;
        case PLANET_STRIPED:
            drawStripedPlanet(planets[i]);
            break;
        case PLANET_RINGED:
            drawRingedPlanet(planets[i]);
            break;
    }
}
      
        DrawRectangleLinesEx((Rectangle){0,0,SCREEN_W,SCREEN_H}, 5, GRAY); // window frame
        DrawRectangle(0, 560, SCREEN_W, 140, GRAY);                          // dashboard
        DrawRectangleLinesEx((Rectangle){ 20, 20, 960, 520 }, 6, GRAY); 
}

    

int main(void){
    InitWindow(SCREEN_W,SCREEN_H,"CelestialZone");
    SetTargetFPS(60);
    for (int i = 0; i < NUM_STARS; i++) {
    stars[i].x = GetRandomValue(0, SCREEN_W);
    stars[i].y = GetRandomValue(0, SCREEN_H);
    stars[i].speed = GetRandomValue(1, 5);
    stars[i].size = GetRandomValue(1, 6);
    stars[i].colour = starColors[GetRandomValue(0, 11)];
}


    while (!WindowShouldClose()) {
       updateScene();
    switch (current) {
        case SCREEN_TITLE:
        if (IsKeyPressed(KEY_ENTER)) {
            current = SCREEN_FLYING;
        }
        break;
        case SCREEN_FLYING:
            flyTime +=  GetFrameTime();
        if (flyTime >3.0f) {
            flyTime = 0;
            current = SCREEN_QUESTION;
        }
        break;

        default: break;
    }
        BeginDrawing();
        ClearBackground(BLACK);
        
        drawScene();
    
         switch (current) {
        case SCREEN_TITLE:
            DrawText("CelestiaZone", 330, 320, 50, WHITE);
            DrawText("Press Enter to start", 360, 400, 25, WHITE);
            break;
        case SCREEN_FLYING:
            drawDashboard();
            break;
        case SCREEN_QUESTION:
            drawDashboard();
            DrawText("Question goes here", 330, 250, 30, WHITE);
            break;
        default:
            break;
    }
   
        EndDrawing();
    
    
    }
    
CloseWindow();
return 0;

}
