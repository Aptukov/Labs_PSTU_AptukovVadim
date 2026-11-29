#include <iostream>
#include <clocale>

using namespace std;

const int N = 8;
int board[N][N]; // 0 - пусто, 1 - ферзь
int path[N];     // Запоминаем номер столбца для каждой строки в успешном решении
bool found = false;

// Проверка безопасности клетки (row, col)
bool isSafe(int row, int col) {
    // 1. Вертикаль выше
    for (int i = 0; i < row; i++) {
        if (board[i][col] == 1) return false;
    }

    // 2. Левая верхняя диагональ
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j] == 1) return false;
    }

    // 3. Правая верхняя диагональ
    for (int i = row - 1, j = col + 1; i >= 0 && j < N; i--, j++) {
        if (board[i][j] == 1) return false;
    }

    return true;
}

// Поиск первого решения без вывода тупиковых веток
void solveFirst(int row) {
    if (found) return;

    if (row == N) {
        found = true;
        return;
    }

    for (int col = 0; col < N; col++) {
        if (found) return;

        if (isSafe(row, col)) {
            board[row][col] = 1;
            path[row] = col; // Запоминаем выбранный столбец для текущей строки

            solveFirst(row + 1);

            if (!found) {
                board[row][col] = 0; // Откат в памяти без вывода на экран
            }
        }
    }
}

// Вывод пошагового построения уже найденного Решения 1 (ровно 8 шагов)
void printCleanSteps() {
    int cleanBoard[N][N] = { 0 };

    for (int step = 0; step < N; step++) {
        int col = path[step];
        cleanBoard[step][col] = 1;

        cout << "Шаг " << step + 1 << " (ставим ферзя в строку " << step + 1
             << ", столбец " << col + 1 << "):\n";

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (cleanBoard[i][j] == 1) {
                    cout << " Q";
                } else {
                    cout << " .";
                }
            }
            cout << "\n";
        }
        cout << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }

    solveFirst(0);

    if (found) {
        printCleanSteps();
    }

    return 0;
}
