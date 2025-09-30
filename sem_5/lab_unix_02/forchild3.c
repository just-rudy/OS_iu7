#include <stdio.h>
#include <math.h>
#include <unistd.h>

// #define OK 0
// #define IO_ERROR 1
// #define SIZE_ERROR 2
// #define EMPTY_ARRAY_ERROR 3
// #define NO_POS_NUMS_ERROR 4
// #define MAX_SIZE 10

int input(int *array, size_t *array_size);
int pos_geometric_mean(const int *array, size_t array_size, double *res);
double n_root(int value, unsigned int n);
int composition(const int *array, size_t array_size);
size_t pos_num(const int *array, size_t array_size);


/**
* Функция для ввода массива
*/
int input(int *array, size_t *array_size)
{
    int rc;
    printf("PID %d: Введите размер массива: ", getpid());
    rc = scanf("%zu", array_size);
    if (rc != 1)
    {
        return 1;
    }
    if (*array_size == 0)
    {
        return 3;
    }
    if (*array_size > 10)
    {
        return 2;
    }
    for (size_t i = 0; i < *array_size; ++i)
    {
        printf("PID %d: Введите элемент массива: ", getpid());
        rc = scanf("%d", &array[i]);
        if (rc != 1)
        {
            return 1;
        }
    }
    return 0;
}

/**
* Функция для подсчета количества положительных элемента массива
*/
size_t pos_num(const int *array, size_t array_size)
{
    size_t num = 0;
    for (size_t i = 0; i < array_size; i++)
    {
        if (array[i] > 0)
        {
            num++;
        }
    }
    return num;
}

/**
* Функция для вычисления корня n-ой степени
*/
double n_root(int value, unsigned int n)
{
    return pow((double)value, 1.0 / n);
}


/**
* Функция для вычисления произведения положительных чисел массива
*/
//int pos_composition(const int *array, size_t array_size)
//{
//    int comp = 1;
//    for (size_t i = 0; i < array_size; ++i)
//    {
//        if (array[i] > 0)
//        {
//            comp *= array[i];
//        }
//    }
//    return comp;
//}

/**
* Функция для вычисления среднего геометрического положительных элементов массива
*/
//int pos_geometric_mean(const int *array, size_t array_size, double *res)
//{
//    unsigned int pos_n = pos_num(array, array_size);
//    if (pos_n == 0)
//    {
//        return 4;
//    }
//    *res = n_root(pos_composition(array, array_size), pos_n);
//    return 0;
//}

/**
* Функция для вычисления среднего геометрического положительных элементов массива за один цикл
*/
int pos_geometric_mean_one_cycle(const int *array, size_t array_size, double *res)
{
    unsigned int pos_n = 0;
    int pos_comp = 1;
    for (size_t i = 0; i < array_size; i++)
    {
        if (array[i] > 0)
        {
            pos_comp *= array[i];
            pos_n++;
        }
    }
    if (pos_n == 0)
    {
        return 4;
    }
    *res = n_root(pos_comp, pos_n);
    return 0;
}

int main(void)
{
    int rc;
    int array[10];
    size_t size;
    double res;
    rc = input(array, &size);
    
    if (rc == 1)
    {
        printf("PID %d: Ошибка: неправильный ввод.", getpid());
        return rc;
    }
    
    if (rc == 2)
    {
        printf("PID %d: Ошибка: размер массива должен быть меньше.", getpid());
        return rc;
    }
    
    if (rc == 3)
    {
        printf("PID %d: Ошибка: пустой массив.", getpid());
        return rc;
    }

    rc = pos_geometric_mean_one_cycle(array, size, &res);

    if (rc == 4)
    {
        printf("PID %d: Ошибка: все числа отрицательные.", getpid());
        return 4;
    }

    printf("PID %d: Среднее геометрическое положительных элементов: %lf\n", getpid(), res);
    return 0;
}