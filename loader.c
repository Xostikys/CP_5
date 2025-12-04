#include <stdio.h>
#include <dlfcn.h>
#include "loader.h"
#include "array_lib.h"
#include "matrix_lib.h"

#define LIB_ARRAY "./libarray.so"
#define LIB_MATRIX "./libmatrix.so"

void load_and_run_array(void) {
    void *lib;
    void (*fill)(int*, int);
    void (*print)(int*, int);
    void (*find_extremum)(int*, int);
    
    int arr[ARRAY_SIZE];
    
    lib = dlopen(LIB_ARRAY, RTLD_LAZY);
    if (!lib) {
        printf("Ошибка загрузки библиотеки %s: %s\n", LIB_ARRAY, dlerror());
        return;
    }
    fill = (void (*)(int*, int))dlsym(lib, "array_fill");
    print = (void (*)(int*, int))dlsym(lib, "array_print");
    find_extremum = (void (*)(int*, int))dlsym(lib, "array_find_extremum");

    if (!fill || !print || !find_extremum) {
        printf("Ошибка получения функций из библиотеки\n");
        dlclose(lib);
        return;
    }
    
    fill(arr, ARRAY_SIZE);
    print(arr, ARRAY_SIZE);
    find_extremum(arr, ARRAY_SIZE);
    
    dlclose(lib);
}

void load_and_run_matrix(void) {
    void *lib;
    void (*fill)(int[MATRIX_ROWS][MATRIX_COLS]);
    void (*print)(int[MATRIX_ROWS][MATRIX_COLS]);
    void (*find_extremum)(int[MATRIX_ROWS][MATRIX_COLS]);
    
    int matrix[MATRIX_ROWS][MATRIX_COLS];
    
    lib = dlopen(LIB_MATRIX, RTLD_LAZY);
    if (!lib) {
        printf("Ошибка загрузки библиотеки %s: %s\n", LIB_MATRIX, dlerror());
        return;
    }
    fill = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))dlsym(lib, "matrix_fill");
    print = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))dlsym(lib, "matrix_print");
    find_extremum = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))dlsym(lib, "matrix_find_extremum");

    if (!fill || !print || !find_extremum) {
        printf("Ошибка получения функций из библиотеки\n");
        dlclose(lib);
        return;
    }
    
    fill(matrix);
    print(matrix);
    find_extremum(matrix);
    
    dlclose(lib);
}