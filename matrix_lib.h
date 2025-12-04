#ifndef MATRIX_LIB_H
#define MATRIX_LIB_H

#define MATRIX_ROWS 8
#define MATRIX_COLS 5

void matrix_fill(int matrix[MATRIX_ROWS][MATRIX_COLS]);
void matrix_print(int matrix[MATRIX_ROWS][MATRIX_COLS]);
void matrix_find_extremum(int matrix[MATRIX_ROWS][MATRIX_COLS]);

#endif