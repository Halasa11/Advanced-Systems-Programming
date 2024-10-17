#include <iostream>
#include "TicTacToe.hpp"

TicTacToe::TicTacToe() : currentPlayer('X') {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            board[i][j] = ' ';
        }
    }
}

void TicTacToe::printBoard() {
    std::cout << "Current Board:\n";
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            std::cout << board[i][j];
            if (j < 2) std::cout << " | "; // Add separator only between columns
        }
        std::cout << "\n"; // Move to the next line after each row
        if (i < 2) std::cout << "---------\n"; // Add separator only between rows
    }
}

bool TicTacToe::makeMove(int row, int col) {
    if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == ' ') {
        board[row][col] = currentPlayer;
        return true;
    }
    return false;
}

void TicTacToe::switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

bool TicTacToe::checkWin() {
    for (int i = 0; i < 3; ++i) {
        // Check rows and columns
        if ((board[i][0] == currentPlayer && board[i][1] == currentPlayer && board[i][2] == currentPlayer) ||
            (board[0][i] == currentPlayer && board[1][i] == currentPlayer && board[2][i] == currentPlayer)) {
            return true;
        }
    }
    // Check diagonals
    if ((board[0][0] == currentPlayer && board[1][1] == currentPlayer && board[2][2] == currentPlayer) ||
        (board[0][2] == currentPlayer && board[1][1] == currentPlayer && board[2][0] == currentPlayer)) {
        return true;
    }
    return false;
}

bool TicTacToe::checkDraw() {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == ' ') {
                return false;
            }
        }
    }
    return true;
}

void TicTacToe::playGame() {
    int row, col;
    while (true) {
        printBoard();
        std::cout << "Player " << currentPlayer << ", enter your move (row and column): ";
        std::cin >> row >> col;

        if (makeMove(row - 1, col - 1)) {
            if (checkWin()) {
                printBoard();
                std::cout << "Player " << currentPlayer << " wins!\n";
                break;
            }
            if (checkDraw()) {
                printBoard();
                std::cout << "It's a draw!\n";
                break;
            }
            switchPlayer();
        } else {
            std::cout << "Invalid move! Try again.\n";
        }
    }
}
