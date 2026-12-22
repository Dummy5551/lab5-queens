#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_K 20

// --- 1 способ: перебор с обычной матрицей ---

// проверяем, не бьют ли ферзя другие ферзи слева
int isSafeMatrix(int board[MAX_K][MAX_K], int k, int row, int col) {
    int i, j;

    // смотрим влево по этой же строке
    for (j = 0; j < col; j++) {
        if (board[row][j] == 1) {
            return 0;
        }
    }

    // смотрим по верхней левой диагонали
    for (i = row, j = col; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j] == 1) {
            return 0;
        }
    }

    // смотрим по нижней левой диагонали
    for (i = row, j = col; i < k && j >= 0; i++, j--) {
        if (board[i][j] == 1) {
            return 0;
        }
    }

    return 1; // клетка свободна, ставить можно
}

// выводим номера строк, в которых стоят ферзи (по столбцам)
void printMatrixSolution(int board[MAX_K][MAX_K], int k, long long count) {
    int i, j;
    printf("%3lld) ", count);
    for (j = 0; j < k; j++) {
        for (i = 0; i < k; i++) {
            if (board[i][j] == 1) {
                printf("%d ", i + 1);
                break;
            }
        }
    }
    printf("\n");
}

// идем по столбцам и пробуем ставить ферзя в каждую строку
void backtrackMatrix(int board[MAX_K][MAX_K], int k, int col, long long *count, int needPrint) {
    int row;
    if (col == k) {
        (*count)++;
        if (needPrint) {
            printMatrixSolution(board, k, *count);
        }
        return;
    }

    for (row = 0; row < k; row++) {
        if (isSafeMatrix(board, k, row, col)) {
            board[row][col] = 1; // ставим ферзя
            backtrackMatrix(board, k, col + 1, count, needPrint);
            board[row][col] = 0; // убираем ферзя (возврат назад)
        }
    }
}

long long solveMatrix(int k, int needPrint) {
    int board[MAX_K][MAX_K];
    int i, j;
    long long count = 0;

    // заполняем доску нулями
    for (i = 0; i < k; i++) {
        for (j = 0; j < k; j++) {
            board[i][j] = 0;
        }
    }

    backtrackMatrix(board, k, 0, &count, needPrint);
    return count;
}

// --- 2 способ: алгоритм Костюка из лекции (через одномерные массивы) ---

// Q - позиции ферзей, S - строки, R - правые диагонали, L - левые диагонали
void queenKostyuk(int j, int n, int Q[], int S[], int R[], int L[], long long *ch, int needPrint) {
    int i, k;
    int offset = n; // сдвиг, чтобы индекс (j - i) не уходил в минус

    for (i = 1; i <= n; i++) {
        // проверяем сразу за один if без циклов, свободны ли строка и обе диагонали
        if (S[i] == 0 && R[j - i + offset] == 0 && L[j + i] == 0) {
            S[i] = 1;
            R[j - i + offset] = 1;
            L[j + i] = 1;
            Q[j] = i;

            if (j == n) {
                (*ch)++;
                if (needPrint) {
                    printf("%3lld) ", *ch);
                    for (k = 1; k <= n; k++) {
                        printf("%d ", Q[k]);
                    }
                    printf("\n");
                }
            } else {
                queenKostyuk(j + 1, n, Q, S, R, L, ch, needPrint);
            }

            // освобождаем строку и диагонали при откате
            S[i] = 0;
            R[j - i + offset] = 0;
            L[j + i] = 0;
        }
    }
}

long long solveKostyuk(int k, int needPrint) {
    int Q[MAX_K + 1];
    int S[MAX_K + 1];
    int R[2 * MAX_K + 2];
    int L[2 * MAX_K + 2];
    int i;
    long long ch = 0;

    // обнуляем массивы перед стартом
    for (i = 0; i <= k; i++) {
        S[i] = 0;
        Q[i] = 0;
    }
    for (i = 0; i <= 2 * k + 1; i++) {
        R[i] = 0;
        L[i] = 0;
    }

    queenKostyuk(1, k, Q, S, R, L, &ch, needPrint);
    return ch;
}

int main(void) {
    int k, needPrint;
    clock_t start, end;
    double timeMatrix, timeKostyuk;
    long long res1, res2;

    printf("Введите количество ферзей K (от 1 до %d): ", MAX_K);
    if (scanf("%d", &k) != 1 || k < 1 || k > MAX_K) {
        printf("Ошибка: введите число от 1 до %d.\n", MAX_K);
        return 1;
    }

    printf("Выводить все расстановки на экран? (1 - да, 0 - нет): ");
    if (scanf("%d", &needPrint) != 1) {
        needPrint = 1;
    }

    printf("\n--- 1. Перебор с матрицей ---\n");
    start = clock();
    res1 = solveMatrix(k, needPrint);
    end = clock();
    timeMatrix = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Найдено расстановок: %lld\n", res1);
    printf("Время работы: %.6f сек.\n", timeMatrix);

    printf("\n--- 2. Алгоритм Костюка ---\n");
    start = clock();
    res2 = solveKostyuk(k, needPrint);
    end = clock();
    timeKostyuk = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Найдено расстановок: %lld\n", res2);
    printf("Время работы: %.6f сек.\n", timeKostyuk);

    return 0;
}
