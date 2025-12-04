#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "array_lib.h"

void array_fill(int *arr, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 101 - 50;
    }
}

void array_print(int *arr, int size) {
    printf("Массив: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void array_find_extremum(int *arr, int size) {
    if (size == 0) {
        printf("Массив пуст\n");
        return;
    }
    
    int min = arr[0], max = arr[0];
    int min_idx = 0, max_idx = 0;
    
    for (int i = 1; i < size; i++) {
        if (arr[i] < min) {
            min = arr[i];
            min_idx = i;
        }
        if (arr[i] > max) {
            max = arr[i];
            max_idx = i;
        }
    }
    
    printf("Минимум: %d, индекс: %d\n", min, min_idx);
    printf("Максимум: %d, индекс: %d\n", max, max_idx);
}