#include <stdio.h>
#include <windows.h>
#include "loader.h"
#include "array_lib.h"
#include "matrix_lib.h"

#define LIB_ARRAY "libarray.dll"
#define LIB_MATRIX "libmatrix.dll"

void load_and_run_array(void) {
    HINSTANCE lib;
    void (*fill)(int*, int);
    void (*print)(int*, int);
    void (*find_extremum)(int*, int);
    
    int arr[ARRAY_SIZE];
    
    lib = LoadLibrary(LIB_ARRAY);
    if (!lib) {
        printf("Ошибка загрузки библиотеки %s\n", LIB_ARRAY);
        return;
    }
    fill = (void (*)(int*, int))GetProcAddress(lib, "array_fill");
    print = (void (*)(int*, int))GetProcAddress(lib, "array_print");
    find_extremum = (void (*)(int*, int))GetProcAddress(lib, "array_find_extremum");

    if (!fill || !print || !find_extremum) {
        printf("Ошибка получения функций из библиотеки\n");
        FreeLibrary(lib);
        return;
    }
    
    fill(arr, ARRAY_SIZE);
    print(arr, ARRAY_SIZE);
    find_extremum(arr, ARRAY_SIZE);
    
    FreeLibrary(lib);
}

void load_and_run_matrix(void) {
    HINSTANCE lib;
    void (*fill)(int[MATRIX_ROWS][MATRIX_COLS]);
    void (*print)(int[MATRIX_ROWS][MATRIX_COLS]);
    void (*find_extremum)(int[MATRIX_ROWS][MATRIX_COLS]);
    
    int matrix[MATRIX_ROWS][MATRIX_COLS];
    
    lib = LoadLibrary(LIB_MATRIX);
    if (!lib) {
        printf("Ошибка загрузки библиотеки %s\n", LIB_MATRIX);
        return;
    }
    fill = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))GetProcAddress(lib, "matrix_fill");
    print = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))GetProcAddress(lib, "matrix_print");
    find_extremum = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))GetProcAddress(lib, "matrix_find_extremum");

    if (!fill || !print || !find_extremum) {
        printf("Ошибка получения функций из библиотеки\n");
        FreeLibrary(lib);
        return;
    }
    
    fill(matrix);
    print(matrix);
    find_extremum(matrix);
    
    FreeLibrary(lib);
}