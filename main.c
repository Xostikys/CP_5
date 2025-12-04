#include <stdio.h>
#include "loader.h"

int main(void) {
    int choice;
    int running = 1;
    
    while (running) {
        printf("\n=== Меню ===\n");
        printf("1 - Работа с массивом (35 элементов)\n");
        printf("2 - Работа с матрицей (8x5)\n");
        printf("0 - Выход\n");
        printf("Выберите: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Некорректный ввод\n");
            continue;
        }
        
        switch (choice) {
            case 1:
                printf("\n--- Работа с массивом ---\n");
                load_and_run_array();
                break;
            case 2:
                printf("\n--- Работа с матрицей ---\n");
                load_and_run_matrix();
                break;
            case 0:
                running = 0;
                printf("Выход из программы\n");
                break;
            default:
                printf("Неверный выбор\n");
        }
    }
    
    return 0;
}