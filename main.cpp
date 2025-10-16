#include <iostream>
using namespace std;

// Struct to represent the game board
struct Board {
    char cells[3][3];
};
// Instructions
void Instructions(){
    cout<< "This game is tic tac Toe \n";
    cout<< " enter your column and row in this format\n";
    cout << "row # space column #\n";
    cout<< "have fun!\n";
}
// Function to initialize the board
void initializeBoard(Board &board) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            board.cells[i][j] = ' ';
}

// Function to display the board
void displayBoard(const Board &board) {
    cout << "\n";
    for (int i = 0; i < 3; ++i) {
        cout << " ";
        for (int j = 0; j < 3; ++j) {
            cout << board.cells[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

// Function to check if a move is valid
bool isValidMove(const Board &board, int row, int col) {
    return row >= 0 && row < 3 && col >= 0 && col < 3 && board.cells[row][col] == ' ';
}

// Function to make a move
void makeMove(Board *board, int row, int col, char player) {
    board->cells[row][col] = player;
}

// Function to check for a win
bool checkWin(const Board &board, char player) {
    for (int i = 0; i < 3; ++i)
        if ((board.cells[i][0] == player && board.cells[i][1] == player && board.cells[i][2] == player) ||
            (board.cells[0][i] == player && board.cells[1][i] == player && board.cells[2][i] == player))
            return true;

    if ((board.cells[0][0] == player && board.cells[1][1] == player && board.cells[2][2] == player) ||
        (board.cells[0][2] == player && board.cells[1][1] == player && board.cells[2][0] == player))
        return true;

    return false;
}

// Function to check for a draw
bool checkDraw(const Board &board) {
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board.cells[i][j] == ' ')
                return false;
    return true;
}

// Main game loop
int main() {
    Instructions();
    Board gameBoard;
    initializeBoard(gameBoard);

    char currentPlayer = 'X';
    int row, col;

    while (true) {
        displayBoard(gameBoard);
        cout << "Player " << currentPlayer << ", enter your move (row and column: 0-2): ";
        cin >> row >> col;

        if (!isValidMove(gameBoard, row, col)) {
            cout << "Invalid move. Try again.\n";
            continue;
        }

        makeMove(&gameBoard, row, col, currentPlayer);

        if (checkWin(gameBoard, currentPlayer)) {
            displayBoard(gameBoard);
            cout << "Player " << currentPlayer << " wins!\n";
            break;
        }

        if (checkDraw(gameBoard)) {
            displayBoard(gameBoard);
            cout << "It's a draw!\n";
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    return 0;
}
