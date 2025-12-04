#include <stdio.h>
#include "loader.h"
#include "array_lib.h"
#include "matrix_lib.h"

#ifdef _WIN32
    #include <windows.h>
    #define LIB_ARRAY "libarray.dll"
    #define LIB_MATRIX "libmatrix.dll"
#else
    #include <dlfcn.h>
    #define LIB_ARRAY "./libarray.so"
    #define LIB_MATRIX "./libmatrix.so"
#endif

void load_and_run_array(void) {
    void *lib;
    void (*fill)(int*, int);
    void (*print)(int*, int);
    void (*find_extremum)(int*, int);
    
    int arr[ARRAY_SIZE];
    
#ifdef _WIN32
    lib = LoadLibrary(LIB_ARRAY);
    if (!lib) {
        printf("Ошибка загрузки библиотеки %s\n", LIB_ARRAY);
        return;
    }
    fill = (void (*)(int*, int))GetProcAddress((HINSTANCE)lib, "array_fill");
    print = (void (*)(int*, int))GetProcAddress((HINSTANCE)lib, "array_print");
    find_extremum = (void (*)(int*, int))GetProcAddress((HINSTANCE)lib, "array_find_extremum");
#else
    lib = dlopen(LIB_ARRAY, RTLD_LAZY);
    if (!lib) {
        printf("Ошибка загрузки библиотеки %s: %s\n", LIB_ARRAY, dlerror());
        return;
    }
    fill = (void (*)(int*, int))dlsym(lib, "array_fill");
    print = (void (*)(int*, int))dlsym(lib, "array_print");
    find_extremum = (void (*)(int*, int))dlsym(lib, "array_find_extremum");
#endif

    if (!fill || !print || !find_extremum) {
        printf("Ошибка получения функций из библиотеки\n");
#ifdef _WIN32
        FreeLibrary((HINSTANCE)lib);
#else
        dlclose(lib);
#endif
        return;
    }
    
    fill(arr, ARRAY_SIZE);
    print(arr, ARRAY_SIZE);
    find_extremum(arr, ARRAY_SIZE);
    
#ifdef _WIN32
    FreeLibrary((HINSTANCE)lib);
#else
    dlclose(lib);
#endif
}

void load_and_run_matrix(void) {
    void *lib;
    void (*fill)(int[MATRIX_ROWS][MATRIX_COLS]);
    void (*print)(int[MATRIX_ROWS][MATRIX_COLS]);
    void (*find_extremum)(int[MATRIX_ROWS][MATRIX_COLS]);
    
    int matrix[MATRIX_ROWS][MATRIX_COLS];
    
#ifdef _WIN32
    lib = LoadLibrary(LIB_MATRIX);
    if (!lib) {
        printf("Ошибка загрузки библиотеки %s\n", LIB_MATRIX);
        return;
    }
    fill = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))GetProcAddress((HINSTANCE)lib, "matrix_fill");
    print = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))GetProcAddress((HINSTANCE)lib, "matrix_print");
    find_extremum = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))GetProcAddress((HINSTANCE)lib, "matrix_find_extremum");
#else
    lib = dlopen(LIB_MATRIX, RTLD_LAZY);
    if (!lib) {
        printf("Ошибка загрузки библиотеки %s: %s\n", LIB_MATRIX, dlerror());
        return;
    }
    fill = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))dlsym(lib, "matrix_fill");
    print = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))dlsym(lib, "matrix_print");
    find_extremum = (void (*)(int[MATRIX_ROWS][MATRIX_COLS]))dlsym(lib, "matrix_find_extremum");
#endif

    if (!fill || !print || !find_extremum) {
        printf("Ошибка получения функций из библиотеки\n");
#ifdef _WIN32
        FreeLibrary((HINSTANCE)lib);
#else
        dlclose(lib);
#endif
        return;
    }
    
    fill(matrix);
    print(matrix);
    find_extremum(matrix);
    
#ifdef _WIN32
    FreeLibrary((HINSTANCE)lib);
#else
    dlclose(lib);
#endif
}