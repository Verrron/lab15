#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define N 20
#define M 7

void task_1(void);
void task_2(void);
void task_3(void);
void print_array(int a[M][M]);
void transpose(int a[M][M], int b[M][M]);
void calc_elements(int a[M][M]);
void count_pairs(int a[M][M]);
void max_element(int a[M][M]);

int main(void)
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

    task_1();
    task_2();
    task_3();

    return 0;
}

void task_1(void)
{
    int a[N][N], n, m, k, l, min, max, x, found = 0;

    printf("\nЗадание 1\n");
    printf("Введите количество строк и столбцов (1-20): ");
    if (scanf("%d%d", &n, &m) != 2 || n < 1 || n > N || m < 1 || m > N)
    {
        printf("Неверный размер массива\n");
        return;
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            a[i][j] = i + j;

    printf("    ");
    for (int j = 0; j < m; j++)
        printf("%4d", j);
    printf("\n");

    for (int i = 0; i < n; i++)
    {
        printf("%3d|", i);
        for (int j = 0; j < m; j++)
            printf("%4d", a[i][j]);
        printf("\n");
    }

    printf("\nПравый верхний: %d\n", a[0][m - 1]);
    printf("Левый нижний: %d\n", a[n - 1][0]);
    printf("Правый нижний: %d\n", a[n - 1][m - 1]);
    printf("Левый верхний: %d\n", a[0][0]);
    if (n > 1)
        printf("Элемент второй строки: %d\n", a[1][0]);
    else
        printf("Второй строки нет\n");
    if (m > 1)
        printf("Элемент предпоследнего столбца: %d\n", a[0][m - 2]);
    else
        printf("Предпоследнего столбца нет\n");

    printf("Введите индекс строки: ");
    if (scanf("%d", &k) != 1)
        return;

    if (k >= 0 && k < n)
    {
        min = a[k][0];
        for (int j = 1; j < m; j++)
            if (a[k][j] < min)
                min = a[k][j];
        printf("Минимум строки = %d\n", min);
    }
    else
        printf("Неверный индекс строки\n");

    printf("Введите индекс столбца: ");
    if (scanf("%d", &l) != 1)
        return;

    if (l >= 0 && l < m)
    {
        max = a[0][l];
        for (int i = 1; i < n; i++)
            if (a[i][l] > max)
                max = a[i][l];
        printf("Максимум столбца = %d\n", max);
    }
    else
        printf("Неверный индекс столбца\n");

    printf("Введите значение для поиска на главной диагонали: ");
    if (scanf("%d", &x) != 1)
        return;

    for (int i = 0; i < n && i < m; i++)
        if (a[i][i] == x)
        {
            printf("Элемент найден: a[%d][%d] = %d\n", i, i, x);
            found = 1;
        }
    if (found == 0)
        printf("Элемент не найден\n");
}

void task_2(void)
{
    int a[M][M], b[M][M];

    printf("\nЗадание 2\n");

    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++)
            a[i][j] = -10 + rand() % 21;

    printf("Исходный массив:\n");
    print_array(a);

    transpose(a, b);
    printf("Транспонированный массив:\n");
    print_array(b);

    printf("\nРасчеты для исходного массива:\n");
    calc_elements(a);
    count_pairs(a);
    max_element(a);
}

void print_array(int a[M][M])
{
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < M; j++)
            printf("%4d", a[i][j]);
        printf("\n");
    }
}

void transpose(int a[M][M], int b[M][M])
{
    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++)
            b[j][i] = a[i][j];
}

void calc_elements(int a[M][M])
{
    int s1 = 0, s2 = 0, s5 = 0, s6 = 0, s7 = 0;
    int k3 = 0, k4 = 0, k5 = 0, k6 = 0;

    for (int i = 0; i < M; i++)
    {
        if (a[i][1] > 10)
            s1 += a[i][1];
        if (a[2][i] <= 25)
            s2 += a[2][i];
        if (a[0][i] != 0)
            k3++;
        if (a[i][1] < -5)
            k4++;
        if (a[i][2] % 2 == 0)
        {
            s5 += a[i][2];
            k5++;
        }
        if (a[3][i] % 3 == 0)
        {
            s6 += a[3][i];
            k6++;
        }
        if (a[4][i] < 0)
            s7 += a[4][i];
    }

    printf("1. Сумма элементов 2-го столбца > 10: %d\n", s1);
    printf("2. Сумма элементов 3-й строки <= 25: %d\n", s2);
    printf("3. Количество ненулевых элементов 1-й строки: %d\n", k3);
    printf("4. Количество элементов 2-го столбца < -5: %d\n", k4);
    if (k5 > 0)
        printf("5. Среднее четных элементов 3-го столбца: %.2f\n", (double)s5 / k5);
    else
        printf("5. Четных элементов в 3-м столбце нет\n");
    if (k6 > 0)
        printf("6. Среднее кратных трем элементов 4-й строки: %.2f\n", (double)s6 / k6);
    else
        printf("6. Кратных трем элементов в 4-й строке нет\n");
    printf("7. Сумма отрицательных элементов 5-й строки: %d\n", s7);
}

void count_pairs(int a[M][M])
{
    int k1 = 0, k2 = 0;

    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++)
        {
            if (j < M - 1 && a[i][j] == a[i][j + 1])
                k1++;
            if (i < M - 1 && a[i][j] == a[i + 1][j])
                k2++;
        }

    printf("Одинаковые соседние пары в строках: %d\n", k1);
    printf("Одинаковые соседние пары в столбцах: %d\n", k2);
    printf("Всего одинаковых соседних пар: %d\n", k1 + k2);
}

void max_element(int a[M][M])
{
    int imax = 0, jmax = 0;

    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++)
            if (a[i][j] >= a[imax][jmax])
            {
                imax = i;
                jmax = j;
            }

    printf("Максимальный элемент = %d, индексы: [%d][%d]\n",
        a[imax][jmax], imax, jmax);
}

void task_3(void)
{
    int a[18][12], sum = 0;

    printf("\nЗадание 3 (вариант 8)\n");
    printf("Зарплата по месяцам (с января по декабрь):\n");

    for (int i = 0; i < 18; i++)
    {
        printf("%2d |", i + 1);
        for (int j = 0; j < 12; j++)
        {
            a[i][j] = (30 + rand() % 41) * 1000;
            printf("%7d", a[i][j]);
        }
        printf("\n");
        sum += a[i][5];
    }

    printf("Общая зарплата за июнь = %d руб.\n", sum);
}
