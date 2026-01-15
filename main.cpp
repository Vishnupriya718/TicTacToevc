#include <iostream>
#include <vector>
using namespace std;

class Player {
private:
    string name;
    char symbol;

public:
    Player(string n, char s) : name(n), symbol(s) {}

    string getName() const { return name; }
    char getSymbol() const { return symbol; }
};

class Board {
private:
    vector<vector<char>> grid;

public:
    Board() : grid(3, vector<char>(3, ' ')) {}

    void display() const {
        cout << "-------------\n";
        for (int i = 0; i < 3; i++) {
            cout << "| ";
            for (int j = 0; j < 3; j++) {
                cout << grid[i][j] << " | ";
            }
            cout << "\n-------------\n";
        }
    }

    bool makeMove(int row, int col, char symbol) {
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && grid[row][col] == ' ') {
            grid[row][col] = symbol;
            return true;
        }
        return false;
    }

    bool checkWin(char symbol) const {
        for (int i = 0; i < 3; i++) {
            if (grid[i][0] == symbol && grid[i][1] == symbol && grid[i][2] == symbol)
                return true;
            if (grid[0][i] == symbol && grid[1][i] == symbol && grid[2][i] == symbol)
                return true;
        }

        if (grid[0][0] == symbol && grid[1][1] == symbol && grid[2][2] == symbol)
            return true;
        if (grid[0][2] == symbol && grid[1][1] == symbol && grid[2][0] == symbol)
            return true;

        return false;
    }

    bool isFull() const {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (grid[i][j] == ' ')
                    return false;
        return true;
    }
};

class TicTacToe {
private:
    Player player1;
    Player player2;
    Board board;

public:
    TicTacToe() : player1("Player 1", 'X'), player2("Player 2", 'O') {}

    int play() {
        Player currentPlayer = player1;
        int row, col;

        while (true) {
            board.display();
            cout << currentPlayer.getName() << " (" << currentPlayer.getSymbol() << "), enter row and column (0-2): ";
            cin >> row >> col;

            if (!board.makeMove(row, col, currentPlayer.getSymbol())) {
                cout << "Invalid move. Try again.\n";
                continue;
            }

            if (board.checkWin(currentPlayer.getSymbol())) {
                board.display();
                cout << currentPlayer.getName() << " wins!\n";
                return (currentPlayer.getSymbol() == 'X') ? 1 : 2;
            }

            if (board.isFull()) {
                board.display();
                cout << "It's a draw!\n";
                return 0;
            }

            currentPlayer = (currentPlayer.getSymbol() == 'X') ? player2 : player1;
        }
    }
};

int main() {
    int xWins = 0;
    int oWins = 0;
    int draws = 0;
    char again = 'y';

    while (again == 'y' || again == 'Y') {
        TicTacToe game;
        int result = game.play();

        if (result == 1) xWins++;
        else if (result == 2) oWins++;
        else draws++;

        cout << "\nScoreboard:\n";
        cout << "X Wins: " << xWins << endl;
        cout << "O Wins: " << oWins << endl;
        cout << "Draws:  " << draws << endl;

        cout << "\nPlay again (y/n): ";
        cin >> again;
    }

    cout << "\nFinal Totals:\n";
    cout << "X Wins: " << xWins << endl;
    cout << "O Wins: " << oWins << endl;
    cout << "Draws:  " << draws << endl;

    return 0;
}
