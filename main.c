#include <stdio.h>
#include <stdlib.h>
#include <locale.h>


double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
int count_positive_before_max(double* ptr_array, int size);
void print_table(double* orig_array, double* new_array, int size);
int find_max_index(double* ptr_array, int size);

int main() {
    setlocale(LC_ALL, "Rus");

    double* ptr_array = NULL;
    double* new_array = NULL;
    int size = 0;
    printf("Введите размер массива: ");
    scanf("%d", &size);
    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }
    if (full_elements(ptr_array, size) == NULL) {
        free(ptr_array);
        return -1;
    }
    new_array = calc_elements(ptr_array, size);
    if (new_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }
    puts("\nИсходный массив:");
    put_elements(ptr_array, size);
    puts("\nПреобразованный массив:");
    put_elements(new_array, size);
    print_table(ptr_array, new_array, size);
    int max_idx = find_max_index(new_array, size);
    printf("\nИндекс максимального элемента в новом массиве: %d (значение: %.2lf)\n", max_idx + 1, new_array[max_idx]);
    int pos_count = count_positive_before_max(new_array, size);
    printf("Количество положительных элементов до максимального: %d\n", pos_count);
    free(ptr_array);
    free(new_array);
    ptr_array = NULL;
    new_array = NULL;
    return 0;
}

double* full_elements(double* ptr_array, int size) {
    if (ptr_array == NULL) return NULL;
    printf("Введите %d вещественных чисел:\n", size);
    for (int i = 0; i < size; i++) {
        printf("a[%d] = ", i + 1);
        if (scanf("%lf", &ptr_array[i]) != 1) {
            puts("Ошибка ввода!");
            return NULL;
        }
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    if (ptr_array == NULL) return NULL;

    double* result = (double*)malloc(size * sizeof(double));
    if (result == NULL) return NULL;

    for (int i = 0; i < size; i++) {
        result[i] = ptr_array[i];
    }

    for (int i = 1; i < size; i += 2) {
        result[i] += 1.0;
    }

    return result;
}

int put_elements(double* ptr_array, int size) {
    if (ptr_array == NULL) return -1;

    for (int i = 0; i < size; i++) {
        printf("%.2lf ", ptr_array[i]);
    }
    printf("\n");
    return 0;
}

void print_table(double* orig_array, double* new_array, int size) {
    printf("\n%-10s %-20s %-20s\n", "Индекс", "Исходное значение", "Новое значение");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%-10d %-20.2lf %-20.2lf\n", i + 1, orig_array[i], new_array[i]);
    }
}

int find_max_index(double* ptr_array, int size) {
    int maxIndex = 0;
    for (int i = 1; i < size; i++) {
        if (ptr_array[i] > ptr_array[maxIndex]) {
            maxIndex = i;
        }
    }
    return maxIndex;
}

int count_positive_before_max(double* ptr_array, int size) {
    int maxIndex = find_max_index(ptr_array, size);
    int countPositive = 0;

    for (int i = 0; i < maxIndex; i++) {
        if (ptr_array[i] > 0) {
            countPositive++;
        }
    }
    return countPositive;
}
