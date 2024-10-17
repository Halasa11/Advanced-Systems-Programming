
class TicTacToe {
public:
    TicTacToe();
    void printBoard();
    bool makeMove(int row, int col);
    bool checkWin();
    bool checkDraw();
    void playGame();

private:
    char board[3][3];
    char currentPlayer;
    void switchPlayer();
};