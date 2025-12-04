#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matrix_lib.h"

void matrix_fill(int matrix[MATRIX_ROWS][MATRIX_COLS]) {
    srand(time(NULL));
    for (int i = 0; i < MATRIX_ROWS; i++) {
        for (int j = 0; j < MATRIX_COLS; j++) {
            matrix[i][j] = rand() % 101 - 50;
        }
    }
}

void matrix_print(int matrix[MATRIX_ROWS][MATRIX_COLS]) {
    printf("Матрица %dx%d:\n", MATRIX_ROWS, MATRIX_COLS);
    for (int i = 0; i < MATRIX_ROWS; i++) {
        for (int j = 0; j < MATRIX_COLS; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void matrix_find_extremum(int matrix[MATRIX_ROWS][MATRIX_COLS]) {
    int min = matrix[0][0], max = matrix[0][0];
    int min_row = 0, min_col = 0;
    int max_row = 0, max_col = 0;
    
    for (int i = 0; i < MATRIX_ROWS; i++) {
        for (int j = 0; j < MATRIX_COLS; j++) {
            if (matrix[i][j] < min) {
                min = matrix[i][j];
                min_row = i;
                min_col = j;
            }
            if (matrix[i][j] > max) {
                max = matrix[i][j];
                max_row = i;
                max_col = j;
            }
        }
    }
    
    printf("Минимум: %d, позиция: [%d][%d]\n", min, min_row, min_col);
    printf("Максимум: %d, позиция: [%d][%d]\n", max, max_row, max_col);
}