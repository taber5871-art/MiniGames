// init
#include <array>



class TickTackToe {
private:

    std::array<int, 9> tttboard = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    bool turn = false;
    int errorcode = 0;

public:
    int WinCheck();
    bool IsBoardTerminal();

    void TakeTurn(int boardlocation);

    // If you need me to explain these, learn C++ for once in your life!
    std::array<int, 9> ShowBoard();

    void StartGame();

    int ShowErrorCode();
    void ClearErrorCode();
};
