// ================================================
// Tic Tac Toe Game
// Author: Tasvib Fatima
// University of Lahore — OOP Project
// Language: C++
// ================================================

#include <iostream>
using namespace std;

// ------------------------------------------------
// CLASS: Board
// ------------------------------------------------
class Board {
private:
    char grid[3][3];

public:
    Board() {
        // Fill board with empty spaces
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                grid[i][j] = ' ';
    }

    void display() {
        cout << "\n";
        for (int i = 0; i < 3; i++) {
            cout << " " << grid[i][0] << " | " << grid[i][1] << " | " << grid[i][2] << endl;
            if (i < 2)
                cout << "---|---|---" << endl;
        }
        cout << "\n";
    }

    bool update(int row, int col, char symbol) {
        if (grid[row][col] == ' ') {
            grid[row][col] = symbol;
            return true;
        }
        return false;
    }

    bool checkWinner(char symbol) {
        // Check rows
        for (int i = 0; i < 3; i++)
            if (grid[i][0] == symbol && grid[i][1] == symbol && grid[i][2] == symbol)
                return true;

        // Check columns
        for (int j = 0; j < 3; j++)
            if (grid[0][j] == symbol && grid[1][j] == symbol && grid[2][j] == symbol)
                return true;

        // Check diagonals
        if (grid[0][0] == symbol && grid[1][1] == symbol && grid[2][2] == symbol)
            return true;
        if (grid[0][2] == symbol && grid[1][1] == symbol && grid[2][0] == symbol)
            return true;

        return false;
    }

    bool isFull() {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (grid[i][j] == ' ')
                    return false;
        return true;
    }
};

// ------------------------------------------------
// CLASS: Player
// ------------------------------------------------
class Player {
public:
    string name;
    char symbol;

    Player(string n, char s) {
        name   = n;
        symbol = s;
    }

    void getMove(int &row, int &col) {
        while (true) {
            cout << name << " (" << symbol << "), enter row and column (1-3): ";
            cin >> row >> col;
            row--; col--;  // Convert to 0-based index
            if (row >= 0 && row < 3 && col >= 0 && col < 3)
                break;
            cout << "Invalid input. Enter numbers between 1 and 3.\n";
        }
    }
};

// ------------------------------------------------
// CLASS: Game
// ------------------------------------------------
class Game {
private:
    Board   board;
    Player  players[2] = { Player("Player 1", 'X'), Player("Player 2", 'O') };
    int     current;

public:
    Game() {
        current = 0;
    }

    void switchPlayer() {
        current = 1 - current;
    }

    void play() {
        cout << "Welcome to Tic Tac Toe!\n";
        cout << "Enter row and column numbers (1-3).\n";

        while (true) {
            board.display();

            int row, col;
            players[current].getMove(row, col);

            if (!board.update(row, col, players[current].symbol)) {
                cout << "That cell is already taken. Try again.\n";
                continue;
            }

            if (board.checkWinner(players[current].symbol)) {
                board.display();
                cout << "Congratulations! " << players[current].name << " wins!\n";
                break;
            }

            if (board.isFull()) {
                board.display();
                cout << "It's a draw!\n";
                break;
            }

            switchPlayer();
        }

        char again;
        cout << "Play again? (y/n): ";
        cin >> again;
        if (again == 'y' || again == 'Y') {
            board = Board();
            current = 0;
            play();
        } else {
            cout << "Thanks for playing!\n";
        }
    }
};

// ------------------------------------------------
// MAIN
// ------------------------------------------------
int main() {
    Game game;
    game.play();
    return 0;
}
