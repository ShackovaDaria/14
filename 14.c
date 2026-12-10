#include <stdio.h>
#include <math.h>
#include <locale.h>

// Прототипы функций
double* full_elements(double *ptr_array, int n);
int put_elements(double *ptr_array, int n);
double* calc_elements(double *ptr_array, int n);
double sum_elements(double *ptr_array, int begin, int end);
int find_element(double *ptr_array, int n, double element);
double z3_var33(double *ptr_array, int n, double A, int k);

int main() {
    setlocale(LC_ALL, "");

    double array[1000];
    int size = 0;
    int choice;

    do {
        printf("\n=== МЕНЮ ===\n");
        printf("1 - Задание 1 (заполнение, обработка, печать)\n");
        printf("2 - Задание 2 (сумма на отрезке и поиск элемента)\n");
        printf("3 - Задание 3, вариант 33 (среднее отклонение от A на k-кратных позициях)\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                printf("Введите размер массива > ");
                scanf("%d", &size);

                if (size <= 0 || size > 1000) {
                    printf("Некорректный размер массива (допустимо от 1 до 1000)\n");
                    size = 0;
                    break;
                }

                full_elements(array, size);
                calc_elements(array, size);
                put_elements(array, size);
                break;
            }
            case 2: {
                if (size <= 0) {
                    printf("Сначала выполните Задание 1 для заполнения массива\n");
                    break;
                }

                int begin, end;
                printf("Введите индекс begin (0..%d): ", size - 1);
                scanf("%d", &begin);
                printf("Введите индекс end (0..%d): ", size - 1);
                scanf("%d", &end);

                if (begin < 0 || end < 0 || begin >= size || end >= size || begin > end) {
                    printf("Некорректный интервал индексов\n");
                } else {
                    double s = sum_elements(array, begin, end);
                    printf("Сумма элементов с %d по %d индекс включительно: %.4lf\n", begin, end, s);
                }

                double target;
                printf("Введите искомое значение элемента: ");
                scanf("%lf", &target);

                int idx = find_element(array, size, target);
                if (idx != -1) {
                    printf("Элемент найден, его индекс: %d\n", idx);
                } else {
                    printf("Элемент не найден (-1)\n");
                }
                break;
            }
            case 3: {
                if (size <= 0) {
                    printf("Сначала выполните Задание 1 для заполнения массива\n");
                    break;
                }

                double A;
                int k;
                printf("Введите значение A: ");
                scanf("%lf", &A);
                printf("Введите кратность k (k > 0): ");
                scanf("%d", &k);

                if (k <= 0) {
                    printf("Параметр k должен быть больше 0\n");
                    break;
                }

                double avg_dev = z3_var33(array, size, A, k);
                printf("Среднее отклонение от A=%.4lf на позициях, кратных %d: %.4lf\n", A, k, avg_dev);
                break;
            }
            case 0:
                printf("Выход из программы\n");
                break;
            default:
                printf("Неверный выбор\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

double* full_elements(double *ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        printf("array[%d] = ", i);
        scanf("%lf", ptr_array + i);
    }
    return ptr_array;
}

int put_elements(double *ptr_array, int n) {
    printf("Элементы массива:\n");
    for (int i = 0; i < n; i++) {
        printf("[%d] = %.4lf\n", i, *(ptr_array + i));
    }
    return n;
}

double* calc_elements(double *ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        *(ptr_array + i) = *(ptr_array + i) + 1.0;
    }
    return ptr_array;
}

double sum_elements(double *ptr_array, int begin, int end) {
    double sum = 0.0;
    for (int i = begin; i <= end; i++) {
        sum += *(ptr_array + i);
    }
    return sum;
}

int find_element(double *ptr_array, int n, double element) {
    for (int i = 0; i < n; i++) {
        if (fabs(*(ptr_array + i) - element) < 1e-9) {
            return i;
        }
    }
    return -1;
}

double z3_var33(double *ptr_array, int n, double A, int k) {
    double sum_diff = 0.0;
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (i % k == 0) {
            sum_diff += fabs(*(ptr_array + i) - A);
            count++;
        }
    }

    if (count == 0) {
        return 0.0;
    }

    return sum_diff / count;
}