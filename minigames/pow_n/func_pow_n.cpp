#include <iostream>
#include <vector>
#include <string>

#include "pow_n.h"
#include "../../utils/backToMenu.h"
#include "../../utils/clearScreen.h"
using namespace std;

void displayPow_n(int rows, int columns, vector<vector<char>>& grid) {

    cout << endl;

    for (int i = 0; i < rows; ++i) {

        cout << "|";
        for (int j = 0; j < columns; ++j) {
            
            if (grid[i][j] == 'X') {
                cout << " X ";
            }
            else if (grid[i][j] == 'O') {
                cout << " O ";
            }
            else {
                cout << " . ";
            }
        }
        cout << "|" << endl;
    }

    // numeros des colonnes sous la grille
    cout << " ";
    for (int j = 1; j <= columns; ++j) {
        if (j < 10) {
            cout << " " << j << " ";
        }
        else {
            cout << " " << j;
        }
    }

    cout << endl << endl;
}

// compte les pions alignes a partir de (line, column) dans une direction (dLine, dColumn)
int countPawns(int rows, int columns, vector<vector<char>>& grid, int line, int column, int dLine, int dColumn, char pawn) {

    int count = 0;
    int i = line + dLine;
    int j = column + dColumn;

    while (i >= 0 && i < rows && j >= 0 && j < columns && grid[i][j] == pawn) {
        count++;
        i = i + dLine;
        j = j + dColumn;
    }

    return count;
}

// on regarde seulement autour du dernier pion joue
bool checkVictory(int rows, int columns, vector<vector<char>>& grid, int line, int column, int power) {

    char pawn = grid[line][column];

    // les 4 directions a tester : horizontale, verticale et les 2 diagonales
    int dLines[4] = {0, 1, 1, 1};
    int dColumns[4] = {1, 0, 1, -1};

    for (int d = 0; d < 4; ++d) {
        // le pion joue + ceux d'un cote + ceux de l'autre cote
        int total = 1 + countPawns(rows, columns, grid, line, column, dLines[d], dColumns[d], pawn) + countPawns(rows, columns, grid, line, column, -dLines[d], -dColumns[d], pawn);

        if (total >= power) {
            return true;
        }
    }

    return false;
}

int askInt(const string& question, int min, int max) {

    string choice;
    while (true) {

        cout << question;
        cin >> choice;

        for (int i = min; i <= max; ++i) {
            if (choice == to_string(i)) return i;
        }

        cout << "Invalid input" << endl;
    }
}

int pow_n() {

    int columns;
    int rows;
    int power;

    cout << "Enter the number of columns: ";
    cin >> columns;

    rows = columns - 2;
    power = columns - 2;

    vector<vector<char>> grid(rows, vector<char>(columns, '.'));

    int player = 1;
    int rounds = 0;
    string message = "";

    while (rounds < rows * columns) {

        clearScreen();
        displayPow_n(rows, columns, grid);

        // message d'erreur du tour precedent (colonne pleine)
        if (message != "") {
            cout << message << endl;
            message = "";
        }

        char pawn = 'X';
        if (player == 2) {
            pawn = 'O';
        }

        cout << "Time to player " << player << " (" << pawn << ")" << endl;
        int column = askInt("Where do you want to play ? ", 1, columns);
        column--;

        // le pion tombe jusqu'a la premiere case vide en partant du bas
        int line = rows - 1;
        while (line >= 0 && grid[line][column] != '.') {
            line--;
        }

        if (line < 0) {
            message = "This column is already full !";
            continue;
        }

        grid[line][column] = pawn;
        rounds++;

        if (checkVictory(rows, columns, grid, line, column, power)) {

            clearScreen();
            displayPow_n(rows, columns, grid);
            cout << "Player " << player << " (" << pawn << ") win !" << endl;

            backToMenu();
            return 0;
        }

        if (player == 1) {
            player = 2;
        }
        else {
            player = 1;
        }
    }

    clearScreen();
    displayPow_n(rows, columns, grid);
    cout << "Tie, grid filled !" << endl;

    backToMenu();
    return 0;
}
