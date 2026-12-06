# CelestiaZone
**Dhruv** · VIT Stellar Web & Tech Round 1 · **Task 3: Event-themed game (Celestial Dive)**

## The game
This is CelestiaZone, an offline, simple and user-friendly space trivia game. You are travelling through the depths of space when you discover an anomalous space entity that seems to surpass the laws of the universe: the one who gave humans consciousness. It has decided to test space travellers by asking them questions about the stars and the knowledge they have gathered with the gift it bestowed.

Answer in time, or the space deity will destroy your ship and never let humans leave Earth again. Every wrong answer makes the deity more impatient and costs you points, and too many wrong answers in a row destroy the spaceship. Answer enough correctly to prove humanity worthy of exploring the mystery of space!

## GAME FLOW: how the game works
TITLE -> EXPLANATION_1 (WHAT THE STORY OF THE GAME IS) -> DIETY_APPEARS -> EXPLANATION_2 (WHAT THE DIETY IS AND EXPLANATION OF HOW TO PLAY THE GAME )-> FLYING SCREEN TO THE QUESTIONS -> QUESTION -> RESULT -> GAMEOVER/WIN (R) -> TITILE

## Status: work in progress
Submitted on 5 Dec as a work in progress. The code is being built and committed step by step until the interview on 7 Dec.

- [Done] Window and scrolling starfield
- [Done] Cockpit view
- [Done] Questions with a timer
- [Done] Score and deity anger meter
- [Done] Win, game over and restart

## Tech stack
- **C (C99)**: entire game logic
- **raylib**: window, graphics, keyboard input, timing
- **Clang** (Apple Clang via Xcode Command Line Tools): compiler
- **pkg-config**: supplies raylib's compiler and linker flags
- **Homebrew**: installing raylib and pkg-config
- **Git + GitHub**: version control and hosting
- **VS Code**: editor

## Setup and run (macOS)
    brew install raylib pkg-config
    clang main.c -o game $(pkg-config --libs --cflags raylib)
    ./game

## Credits
- [raylib](https://www.raylib.com/) by Ramon Santamaria (zlib/libpng license)
