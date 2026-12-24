// init

#include "TickTackToe.h"
#include <array>


int TickTackToe::WinCheck() {
    int result;
    // This checks for vertical, and diagnal wins.
    for (int i = 0; i >= 3; i++) {

        
        // Vertical
        if (TickTackToe::tttboard[i] == TickTackToe::tttboard[i + 3] && TickTackToe::tttboard[i] == TickTackToe::tttboard[i + 6]) {
            result = tttboard[i];
            break;
        }

        // This line of code looks small... But trust me it was big for my brain.
        int row = i * 3;
        // Horizontal

        if (TickTackToe::tttboard[row] == TickTackToe::tttboard[row + 1] && TickTackToe::tttboard[i] == TickTackToe::tttboard[row + 2]) {
            result = TickTackToe::tttboard[i];
            break;
        }
    }

    // Diagnal
    if (TickTackToe::tttboard[4] != 0) {

        if (TickTackToe::tttboard[0] == TickTackToe::tttboard[5] && TickTackToe::tttboard[0] == TickTackToe::tttboard[8] || TickTackToe::tttboard[8] == TickTackToe::tttboard[5] && TickTackToe::tttboard[8] == TickTackToe::tttboard[2]) { // Llllooooonnnng line of code
            result = tttboard[4];
        }
    }
    return result;

}

// This will be good for a future minimax algorithm!!!
bool TickTackToe::IsBoardTerminal() {
    bool terminal = false;

    if (WinCheck() != 0) {
        terminal = true;
    } else {
        // This actually sets it true, because I found it easier to set if false once a blank space shows up instead of keeping track the amount of filled spaces there are!
        terminal = true;
        for (const auto& space : tttboard) {
            if (space == 0) {
                terminal = false;
                break;
            }
        }
    }
    return terminal;
}

void TickTackToe::TakeTurn(int boardlocation) {
    // Checks to make sure things don't crash faster then someone drunk in a car.
    if (!boardlocation > 8 || !boardlocation < 0) {
        errorcode = 1;
    }

    if (!TickTackToe::tttboard[boardlocation] == 0) {
        errorcode = 2;
    }

    // The actual turn logic
    if (errorcode > 0) {
        int State = static_cast<int>(turn) + 1;
        TickTackToe::tttboard[boardlocation] = State;
        turn = !turn;
    }

}

// If you need me to explain these, learn C++ for once in your life!
std::array<int, 9> TickTackToe::ShowBoard() {
    return TickTackToe::tttboard;
}

void TickTackToe::StartGame() {
    TickTackToe::tttboard.fill(0);
    turn = false;
}

int TickTackToe::ShowErrorCode() {
    return errorcode;
}

void TickTackToe::ClearErrorCode() {
    errorcode = 0;
}

// Note to self! If adding anything for next update, Add MINIMAX to this program!!!
