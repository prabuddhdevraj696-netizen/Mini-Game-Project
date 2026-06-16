#include <iostream>

using namespace std;

char board[3][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'} };
char marker;
int player;

void drawBoard() {
    cout << "\n";
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << " \n";
    cout << "\n";
}

bool placeMarker(int slot) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = marker;
        return true;
    }
    return false;
}

int checkWinner() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return player;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return player;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return player;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return player;

    return 0;
}

void resetBoard() {
    char start = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = start++;
        }
    }
}

void play() {
    resetBoard();
    cout << "Enter marker for Player 1 (X or O): ";
    cin >> marker;

    if(marker == 'x') marker = 'X';
    if(marker == 'o') marker = 'O';

    player = 1;
    int winner = 0;
    drawBoard();

    for (int i = 0; i < 9; i++) {
        int slot;
        cout << "Player " << player << " (" << marker << "), enter slot (1-9): ";
        cin >> slot;

        if (slot < 1 || slot > 9) {
            cout << "Invalid slot! Try again.\n";
            i--;
            continue;
        }

        if (!placeMarker(slot)) {
            cout << "Slot occupied! Try again.\n";
            i--;
            continue;
        }

        drawBoard();
        winner = checkWinner();

        if (winner != 0) {
            cout << "Player " << winner << " wins the game!\n";
            break;
        }

        player = (player == 1) ? 2 : 1;
        marker = (marker == 'X') ? 'O' : 'X';
    }

    if (winner == 0) {
        cout << "It's a tie match!\n";
    }
}

int main() {
    char choice;
    do {
        cout << "=== TIC TAC TOE ===\n";
        play();
        cout << "Do you want to play again? (y/n): ";
        cin >> choice;
    } while (choice == 'y' || choice == 'Y');

    cout << "Thanks for playing!\n";
    return 0;
}