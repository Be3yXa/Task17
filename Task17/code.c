#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>

void selectionSort(double* a, int n) {
    if (a == NULL || n <= 1) {
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        double* min_ptr = a + i;

        for (double* curr = a + i + 1; curr < a + n; curr++) {
            if (*curr < *min_ptr) {
                min_ptr = curr;
            }
        }

        if (min_ptr != a + i) {
            double temp = *(a + i);
            *(a + i) = *min_ptr;
            *min_ptr = temp;
        }
    }
}

double* full_elements(double* ptr_array, int size) {
    double a = 0.0;
    double b = 2.0;
    double h = (size > 1) ? (b - a) / (size - 1) : 0.0;
    printf("Вычисленный шаг h = %.4lf\n", h);
    for (int i = 0; i < size; i++) {
        double x = a + i * h;
        *(ptr_array + i) = pow(x, 3) + 3.0 * pow(x, 2) - 3.0 * sin(x);
    }
    ptr_array[0] = -5;
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    double* new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        *(new_array + i) = trunc(*(ptr_array + i));
    }
    return new_array;
}

int put_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%.2lf, ", *(ptr_array + i));
    }
    printf("\n");
    return 0;
}

double* insert_k(double* ptr_arr, int* size, int k, double num) {
    double* temp = (double*)realloc(ptr_arr, (*size + 1) * sizeof(double));
    ptr_arr = temp;
    for (int i = *size; i > k; i--) {
        *(ptr_arr + i) = *(ptr_arr + i - 1);
    }
    *(ptr_arr + k) = num;
    (*size)++;
    return ptr_arr;
}
double* insert_before_first_neg(double* ptr_arr, int* size) {
    for (int i = 0; i < *size; i++) {
        if (*(ptr_arr + i) < 0.0) {
            return insert_k(ptr_arr, size, i, -999.0);
        }
    }
    puts("\nОтрицательных элементов в массиве нет, вставка -999 не выполнена.");
    return ptr_arr;
}

int delete_k(double* ptr_arr, int size, int k) {
    int n = size - 1;
    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n;
}
int delete_less_than_avg(double* ptr_arr, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += *(ptr_arr + i);
    }
    double avg = sum / size;
    printf("\nСреднее арифметическое: %.2lf\n", avg);
    for (int i = 0; i < size; ) {
        if (*(ptr_arr + i) < avg) {
            size = delete_k(ptr_arr, size, i);
        }
        else {
            i++;
        }
    }
    return size;
}

int main() {
    setlocale(LC_CTYPE, "RUS");
    int size;
    puts("Введите размер массива");
    scanf("%d", &size);
    double* ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("Ошибка выделения памяти.");
        return -1;
    }
    full_elements(ptr_array, size);
    double* new_ptr_array = calc_elements(ptr_array, size);
    if (new_ptr_array == NULL) {
        puts("Ошибка выделения памяти под новый массив.");
        free(ptr_array);
        return -1;
    }
    printf("\nИсходный массив (y = x^3 + 3x^2 - 3sin(x)):\n");
    put_elements(ptr_array, size);
    printf("\nНовый массив (без дробной части):\n");
    put_elements(new_ptr_array, size);
    selectionSort(new_ptr_array, size);
    printf("\nНовый массив после сортировки selectionSort:\n");
    put_elements(new_ptr_array, size);
    new_ptr_array = insert_before_first_neg(new_ptr_array, &size);
    printf("\nМассив после попытки вставки -999 перед первым отрицательным (размер %d эл.):\n", size);
    put_elements(new_ptr_array, size);
    int current_size = delete_less_than_avg(new_ptr_array, size);
    printf("\nМассив после удаления элементов меньше среднего (осталось %d эл.):\n", current_size);
    put_elements(new_ptr_array, current_size);
    free(ptr_array);
    free(new_ptr_array);
    return 0;
}