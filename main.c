#include "raylib.h"
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#define SCREEN_W 1000
#define SCREEN_H 700
#define START_POINTS 3
#define START_POINTS  3
#define POINTS_RIGHT  1
#define POINTS_WRONG  1
#define WIN_POINTS    10
#define MAX_ANGER     5
#define QUESTION_TIME 30.0f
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
Color planetColours[] = {
    (Color){ 190,  80,  60, 255 },   // rusty red, like Mars
    (Color){ 215, 170, 120, 255 },   // sandy, like Jupiter
    (Color){ 230, 205, 150, 255 },   // pale gold, like Saturn
    (Color){ 100, 160, 220, 255 },   // icy blue, like Neptune
    (Color){ 120, 200, 190, 255 },   // teal, like Uranus
    (Color){ 170, 120, 200, 255 },   // purple, alien world
    (Color){ 120, 180, 100, 255 }    // green, alien world
};
#define NUM_PLANET_COLOURS (int)(sizeof(planetColours) / sizeof(planetColours[0]))
typedef enum { SCREEN_TITLE, 
    SCREEN_FLYING,
    SCREEN_EXPLANATION_1,
    SCREEN_DEITY,
    SCREEN_DEITY_2,
    SCREEN_EXPLANATION_2,
    SCREEN_QUESTION,
    SCREEN_RESULT,
    SCREEN_GAMEOVER,
    SCREEN_WIN,
 } Screen;
Screen current = SCREEN_TITLE;
float flyTime = 0;
int currentQ = 0;
bool lastCorrect = false;
int points = START_POINTS;
int anger = 0;
float timeLeft = QUESTION_TIME;
bool timedOut = false;

int answeredCount = 0;
typedef struct {
    const char *text;
    const char *options[4];
    int correct_option;
    const char *diety_response;

} Question;
Question questions[] = {
    {
        "Which constellation contains the stars\nBetelgeuse and Rigel?",
        { "Scorpius", "Orion", "Taurus", "Gemini" },
        1,
        "Betelgeuse is Orion's red shoulder and\nRigel is his blue-white foot."
    },
    {
        "The Big Dipper is part of which constellation?",
        { "Ursa Minor", "Draco", "Ursa Major", "Cassiopeia" },
        2,
        "Ursa Major means \"Great Bear\".\nThe Dipper is only its tail and back."
    },
    {
        "Which star is known as the North Star?",
        { "Polaris", "Sirius", "Vega", "Betelgeuse" },
        0,
        "Polaris is not the brightest star,\njust the one that barely moves."
    },
    {
        "In Indian tradition, Polaris is known as:",
        { "Shukra", "Rohini", "Arundhati", "Dhruva Tara" },
        3,
        "In legend, the steadfast prince Dhruva\nwas given a fixed place in the sky."
    },
    {
        "What is the brightest star in the night sky\n(other than the Sun)?",
        { "Canopus", "Arcturus", "Sirius", "Vega" },
        2,
        "Sirius is called the Dog Star and sits in Canis Major."
    },
    {
        "How many constellations are officially\nrecognised by the IAU?",
        { "48", "88", "64", "110" },
        1,
        "The 88 constellations together cover\nthe entire sky with no gaps."
    },
    {
        "What shape does Cassiopeia make in the sky?",
        { "A W (or M)", "A cross", "A triangle", "A square" },
        0,
        "Cassiopeia was a vain queen in Greek myth,\nplaced in the sky on her throne."
    },
    {
        "What does a light-year measure?",
        { "Time", "Speed", "Brightness", "Distance" },
        3,
        "One light-year is about 9.46 trillion kilometres."
    },
    {
        "What is the nearest large spiral galaxy\nto the Milky Way?",
        { "Triangulum", "Andromeda", "Whirlpool", "Sombrero" },
        1,
        "Andromeda is about 2.5 million light-years away and\nvisible to the naked eye from dark skies."
    },
    {
        "The Pleiades star cluster is popularly called the:",
        { "Three Kings", "Hunter's Belt", "Seven Sisters", "Twin Lights" },
        2,
        "In Indian astronomy the Pleiades are the nakshatra Krittika."
    },
    {
        "Which constellation has the red star\nAntares at its heart?",
        { "Sagittarius", "Leo", "Libra", "Scorpius" },
        3,
        "Antares means \"rival of Mars\" because of its red colour."
    },
    {
        "The three bright stars in a straight line\nin Orion are called:",
        { "Orion's Belt", "Orion's Sword", "Orion's Bow", "Orion's Crown" },
        0,
        "The belt stars are Alnitak, Alnilam and Mintaka."
    },
    {
        "What colour are the hottest stars?",
        { "Red", "Yellow", "Blue", "Orange" },
        2,
        "Blue stars can be over 30,000 degrees C at the surface.\nRed stars are the coolest."
    },
    {
        "What type of star is Betelgeuse?",
        { "White dwarf", "Red supergiant", "Neutron star", "Yellow dwarf" },
        1,
        "Placed where the Sun is, Betelgeuse would swallow\nthe orbits of Mercury, Venus, Earth and Mars."
    },
    {
        "What type of star is our Sun?",
        { "Red giant", "Blue giant", "White dwarf", "Yellow dwarf" },
        3,
        "The Sun is middle-aged, about 4.6 billion years old."
    },
    {
        "How long does sunlight take to reach Earth?",
        { "About 8 seconds", "About 8 minutes", "About 8 hours", "About 8 days" },
        1,
        "You always see the Sun as it was roughly 8 minutes ago."
    },
    {
        "A star pattern that is NOT an official constellation\n(like the Big Dipper) is called:",
        { "An asterism", "A nebula", "A cluster", "A quasar" },
        0,
        "The Summer Triangle is another famous asterism."
    },
    {
        "What is a \"shooting star\" actually?",
        { "A star falling out of the sky", "A comet's tail", "A meteor burning up in Earth's atmosphere", "A satellite reflecting sunlight" },
        2,
        "Most meteors are smaller than a grain of sand."
    },
    {
        "Which meteor shower peaks every August?",
        { "Leonids", "Geminids", "Orionids", "Perseids" },
        3,
        "The Perseids come from debris left by Comet Swift-Tuttle."
    },
    {
        "In Indian astronomy, the Big Dipper is known as:",
        { "Navagraha", "Saptarishi", "Krittika", "Dhruva" },
        1,
        "Saptarishi means the \"Seven Sages\"."
    },
    {
        "Which star pair in the Saptarishi is traditionally\nshown to newlyweds in Hindu weddings?",
        { "Vasishtha and Arundhati", "Rohini and Chandra", "Ashwini and Bharani", "Swati and Chitra" },
        0,
        "In Western names this pair is Mizar and Alcor,\nonce used as an eyesight test."
    },
    {
        "Which star is NOT part of the Summer Triangle?",
        { "Vega", "Deneb", "Sirius", "Altair" },
        2,
        "The Summer Triangle connects the constellations\nLyra, Cygnus and Aquila."
    },
    {
        "What shape is our Milky Way galaxy?",
        { "Elliptical", "Irregular", "Ring", "Barred spiral" },
        3,
        "Our solar system sits in a minor arm,\nabout halfway out from the centre."
    },
    {
        "Which is the smallest of the 88 constellations?",
        { "Crux (Southern Cross)", "Equuleus", "Ursa Minor", "Lyra" },
        0,
        "Crux appears on the flags of Australia,\nNew Zealand and Brazil."
    },
    {
        "Which is the largest of the 88 constellations?",
        { "Virgo", "Hydra", "Ursa Major", "Orion" },
        1,
        "Hydra, the water snake, stretches across\nmore than a quarter of the sky."
    },
    {
        "Which planet is called both the \"Morning Star\"\nand the \"Evening Star\"?",
        { "Mars", "Jupiter", "Venus", "Mercury" },
        2,
        "After the Moon, Venus is the brightest\nnatural object in the night sky."
    },
    {
        "Why does Polaris seem to stay still while\nother stars move across the sky?",
        { "It is the closest star to Earth", "It lies almost in line with Earth's axis", "It moves at the same speed as Earth", "It is the brightest star" },
        1,
        "Every other star appears to circle\naround Polaris each night."
    },
    {
        "How is Betelgeuse expected to end its life?",
        { "As a planetary nebula", "As a brown dwarf", "As a comet", "In a supernova explosion" },
        3,
        "When it explodes, it may be bright enough\nto see in daylight for weeks."
    },
    {
        "Which space telescope, launched in 2021,\nobserves mainly in infrared?",
        { "Hubble", "Kepler", "James Webb", "Chandra" },
        2,
        "Its main mirror is made of 18 gold-coated\nhexagonal segments."
    },
    {
        "The band of constellations the Sun appears to pass\nthrough during a year is called:",
        { "The Galactic Plane", "The Zodiac", "The Celestial Pole", "The Asterism" },
        1,
        "Indian astronomy divides this band into\n12 rashis and 27 nakshatras."
    }
};

int numQuestions = sizeof(questions) / sizeof(questions[0]);
int order[sizeof(questions)/sizeof(questions[0])];
int orderPos = 0;
void handleAnswer(bool correct) {
    answeredCount++;
    lastCorrect = correct;
    if (correct)
    {
        points += POINTS_RIGHT;
    }
    else {
        points -= POINTS_WRONG;
        if (anger < MAX_ANGER) 
        {
            anger++;
            
        } 
    }
    if (points<1 || anger >= MAX_ANGER) {
        current = SCREEN_GAMEOVER;
        
    } else if (points >= WIN_POINTS)
    {
        current = SCREEN_WIN;

    }
    else {
        current = SCREEN_RESULT;

    }
    }

Color deityColour(void) {
    int fade = 43*anger;
    return (Color){255,255 - fade,255-fade,255};
}
void drawDeityOrb(float cx, float cy,float scale, Color core) {
    float t = (float)GetTime();
    float pulse = sin(t * (2.0f+anger));
    float coreR = (60 + 4*pulse)*scale;

    for (int k = 5; k>=1;k--) {
        DrawCircle((int)cx, (int)cy,coreR + k*12*scale, Fade(WHITE,0.06f));
    }
    DrawCircle((int)cx,(int)cy,coreR,core);
    DrawRing((Vector2){ cx, cy }, coreR - 4*scale, coreR, 0, 360, 64, LIGHTGRAY);
    float ringR = (110 + 30 * pulse)*scale;            
    Color ringColour = Fade((Color){ 255, 240, 170, 255 }, 0.6f + 0.3f * pulse);
    DrawRing((Vector2){ cx, cy }, ringR - 3 * scale, ringR + 3 * scale, 0, 360, 64, ringColour);
}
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
        DrawText(TextFormat("POINTS: %d", points), 40, 600, 28, GREEN);
        DrawText(TextFormat("ANGER: %d / %d", anger, MAX_ANGER), 675, 600, 28, RED);
        Color timeColor = (timeLeft <= 5.0f) ? RED : YELLOW;
        DrawText(TextFormat("TIME: %.1f", timeLeft), 40, 640, 28, timeColor);

        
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
        planets[i].colour = planetColours[GetRandomValue(0, NUM_PLANET_COLOURS - 1)];
        planets[i].radius = GetRandomValue(25, 60);
        planets[i].type = GetRandomValue(0, 2);     // 0 = plain, 1 = striped, 2 = ringed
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

void drawStoryPanel(const char *heading, const char *body) {
    DrawRectangle(60, 80, 880, 420, Fade(BLACK, 0.85f));
    DrawRectangleLines(60, 80, 880, 420, SKYBLUE);
    DrawText(heading, 90, 110, 32, GOLD);
    DrawText(body, 90, 170, 22, WHITE);
    DrawText("Press ENTER to continue", 90, 450, 20, GRAY);
}
void drawStoryPanel_end(const char *heading, const char *body) {
    DrawRectangle(60, 80, 880, 420, Fade(BLACK, 0.85f));
    DrawRectangleLines(60, 80, 880, 420, SKYBLUE);
    DrawText(heading, 90, 110, 32, GOLD);
    DrawText(body, 90, 170, 22, WHITE);
}
void shuffleQuestions(void) {
    for (int i =0; i < numQuestions; i++) {
        order[i] = i;

    }
    for (int i = numQuestions -1; i>0;i--) {
        int j = GetRandomValue(0,i);
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
    orderPos = 0;
    currentQ = order[0];

}
void nextQuestion(void) {
    orderPos++ ;
    if (orderPos >= numQuestions) {
        shuffleQuestions();
    } else {
        currentQ = order[orderPos]; 
    }
}
void resetGame(void) {
    points = START_POINTS;
    anger = 0;
    shuffleQuestions();
    flyTime = 0;
    lastCorrect = false;
    current = SCREEN_TITLE;
    timeLeft = QUESTION_TIME;
    timedOut = false;
    answeredCount = 0;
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
    for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].colour = planetColours[GetRandomValue(0, NUM_PLANET_COLOURS - 1)];
}
    shuffleQuestions();
    while (!WindowShouldClose()) {
       updateScene();
    switch (current) {
        case SCREEN_TITLE:
        if (IsKeyPressed(KEY_ENTER)) {
            current = SCREEN_EXPLANATION_1;
        }
        break;
        case SCREEN_EXPLANATION_1:
      
        if (IsKeyPressed(KEY_ENTER)) {
            current = SCREEN_DEITY;

        }
        break;
        case SCREEN_DEITY:
        
        if (IsKeyPressed(KEY_ENTER)) {
            current = SCREEN_DEITY_2;
        }
        break;
        case SCREEN_DEITY_2:
        if (IsKeyPressed(KEY_ENTER)) {
            current = SCREEN_EXPLANATION_2;}
            break; 
        case SCREEN_EXPLANATION_2:
        
        if (IsKeyPressed(KEY_ENTER)) {
            current = SCREEN_FLYING;
        }
        break;
        case SCREEN_FLYING:
            flyTime +=  GetFrameTime();
        if (flyTime >3.0f) {
            flyTime = 0;
            timeLeft = QUESTION_TIME;
            timedOut = false;
            current = SCREEN_QUESTION;
        }
        break;
        case SCREEN_QUESTION: {
        int chosen = -1;
          if(IsKeyPressed(KEY_ONE))   chosen = 0;
         if(IsKeyPressed(KEY_TWO))   chosen = 1;
         if(IsKeyPressed(KEY_THREE)) chosen = 2;
         if(IsKeyPressed(KEY_FOUR))  chosen = 3;
         if (chosen != -1) {
            handleAnswer(chosen == questions[currentQ].correct_option);

         }else {
            timeLeft -= GetFrameTime();
            if (timeLeft <= 0) {
                timeLeft = 0;
                timedOut = true;
                handleAnswer(false);    
            }
         }
        }
        break;
        case SCREEN_RESULT:
        if (IsKeyPressed(KEY_ENTER)) {
            nextQuestion();
            current = SCREEN_FLYING;
        }
        break;
        case SCREEN_GAMEOVER:
        
        case SCREEN_WIN:
        if (IsKeyPressed(KEY_R)) {
        resetGame();
    }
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
        case SCREEN_EXPLANATION_1:
            drawDashboard();
              drawStoryPanel("Welcome travellers!", "You are travelling across the universe to explore the mysteries\n"
             "of the cosmos. Along the way, you will encounter a powerful deity\n"
             "who will test your knowledge of astronomy. Answer their questions\n"
             "correctly to earn their favor and continue your journey. But beware,\n"
             "for if you fail to answer correctly, the deity's anger will grow,\n"
             "and you may find yourself facing a perilous fate. Good luck!");
            break;
        case SCREEN_DEITY:
            drawDashboard();
            drawStoryPanel("The Deity Appears!",
            "A powerful deity appears before you, her eyes\n"
            "glowing with an otherworldly light. She speaks in\n"
            "a voice that echoes across the universe.\n"
            "\n"
            "Answer wisely, for your fate hangs in the balance.");
            
            break;
        
        case SCREEN_EXPLANATION_2:
            drawDashboard();
            drawStoryPanel("The Deity's Challenge", "The deity has posed a question to you, and you must answer it correctly\n to earn their favor."
            " If you answer incorrectly, the deity's anger will grow,\n and you may face dire consequences. Take your time,\n and choose your answer carefully."
            " Choose options 1-4 from your\nkeyboard to answer the question. Reach 10 points to win."); 
            break;
        case SCREEN_DEITY_2:
        drawDeityOrb(500, 280, 1.0f,WHITE);
        DrawText("Press ENTER to continue", 380, 500, 20, GRAY);
        break;
        case SCREEN_QUESTION:
            drawDashboard();
            drawDeityOrb(880,130,0.35f,deityColour());
            DrawRectangle(60, 80, 880, 420, Fade(BLACK, 0.85f));
            DrawRectangleLines(60, 80, 880, 420, SKYBLUE);
            DrawText(questions[currentQ].text,90,110,26,WHITE);
            for (int i = 0; i < 4; i++) {
                DrawText(TextFormat("%d) %s", i + 1, questions[currentQ].options[i]), 110,220 + i*50,24,SKYBLUE);
            }
            break;
        case SCREEN_RESULT:
            drawDashboard();
            const char *heading;
            if (timedOut) {
                heading = "Time's up!";

            }else if (lastCorrect) {
                heading = "Correct!";
            }
            else {
                heading = "Wrong...";
            }
            drawStoryPanel(heading, questions[currentQ].diety_response);
            drawDeityOrb(880,130,0.35f,deityColour());
            break;
        case SCREEN_GAMEOVER:
            drawDashboard();
              DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(RED, 0.3f));
            drawStoryPanel_end("SHIP DESTROYED",
             "The deity's patience has run out.\n"
             "Humanity will not leave Earth again.\n"
             "\n"
             "Press R to try again.");
             drawDeityOrb(800,200,0.6f,deityColour());
             break;
                
            
            break;
        case SCREEN_WIN:
             drawDashboard();
             
            drawStoryPanel_end("THE DEITY APPROVES",
                    "You have proven humanity worthy.\n"
                    "The stars are yours to explore.\n"
                    "\n"
                     "Press R to play again.");
            drawDeityOrb(800, 200, 0.6f, deityColour());
                    break;
        default:
            break;
    }
   
        EndDrawing();
    
    
    }
    
CloseWindow();
return 0;

} 
