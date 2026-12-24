// init

#include <ctime>
#include <array>
#include <cstdlib>

// Tick Tack Toe module
#include "TickTackToe.h"

#define EXPORT extern "C" __declspec(dllexport)



static bool isSeeded = false;

// RPS NAMESHEET: WHO PUT THIS IN MY COMMENT? -> asdfiaspdofiasldfjlksdjfkljldskfj lkasd jklsdalkjasdlkjfsadflkjfsdljkkljfsdf kljkjsdfakl lkjd YOU FATASS LITTLE FUCKER
// PAPER = 0
// ROCK = 1
// SCISSORS = 2
// THIS DATA CHOICE IS USED ON BOTH RPS STATES INPUT PLAYER OR OUTPUT AI
// 0 = TIE
// 1 = LOSE
// 2 = WIN
// THIS SECOND SET IS FOR OUTPUT WIN OR LOSE CONDITION VALUES!


// Main RPS
EXPORT int PlayRPSGame(int player, int* outAImove) {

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

// Main TTT

// BOARD LOGIC:
// 0, 1, 2, 3, 4, 5, 6, 7, 8 ARE ALL LAID OUT INTO A GRID!
// 0 = NONE
// 1 = X
// 2 = O
// FOR WINNING:
// 0 = NO ONE WON!
// 1 = X WON
// 2 = O WON

TickTackToe ttt;

EXPORT void StartTTTGame() {
    ttt.StartGame();
}

EXPORT bool TTTPLayTurn(int LocationToPlay) { // TTTTT Used to be the OG acronym. Rest in peace...
    ttt.TakeTurn(LocationToPlay);

    if (ttt.WinCheck() > 0) {
        return true;
    }
    return false;
}

EXPORT int TTTErrorCheck(bool ClearErrorCode) {
    
    if (ClearErrorCode == true) {
        ttt.ClearErrorCode(); 
    }
    return ttt.ShowErrorCode();
}

