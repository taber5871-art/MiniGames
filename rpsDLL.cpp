// init

#include <ctime>
#include <cstdlib>

#define EXPORT extern "C" __declspec(dllexport)

static bool isSeeded = false;

// RPS NAMESHEET:
// PAPER = 0
// ROCK = 1
// SCISSORS = 2
// THIS DATA CHOICE IS USED ON BOTH RPS STATES INPUT PLAYER OR OUTPUT AI
// 0 = TIE
// 1 = LOSE
// 2 = WIN
// THIS SECOND SET IS FOR OUTPUT WIN OR LOSE CONDITION VALUES!

// Main
EXPORT int PlayGame(int player, int* outAImove) {

    // Flush previous random garbage data
    if (!isSeeded) {
        srand(static_cast<unsigned int>(time(0)));
        isSeeded = true;
    }
    // RPS Logic.
    int aimove = rand() % 3;
    *outAImove = aimove;
    return (player - aimove + 3) % 3;
}



