#define _CRT_SECURE_NO_DEPRECATE

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>

#define PI 3.14159265358979323846
#define EPSILON 1e-9
#define n 10
#define eps 0.01
#define GRAPH_HEIGHT 20
#define GRAPH_WIDTH 60

double keybord_input();
double funcY(double x);
double funcV(double x);
void tabulation_V(double xn, double k, double h);
void tabulation_Y(double xn, double k, double h);
void graph();


double keybord_input()
{
    double x = 0;
    if (scanf("%lf", &x) != 1) {
        printf("Ошибка! Введите корректное число.\n");
    }
    return x;
}

double funcY(double x)
{
    double y = 0;
    if (x != 0) {
        y = cos(2.0 / x) - 2.0 * sin(1.0 / x) + (1.0 / x);
        return y;
    }
    else {
        puts("Ошибка! Введите корректное число.\n");
        return 0;
    }
}

double funcV(double x)
{
    double v = 0;
    if (x > 0) {
        if (x > PI) {
            v = pow(fabs(cos(x)), x);
        }
        else {
            v = pow(x, cos(x));
        }
        return v;
    }
    else if (fabs(((2.0 * x) / PI) - (round((2.0 * x) / PI))) < EPSILON) {
        if (x > PI) {
            v = pow(fabs(cos(x)), x);
        }
        else {
            v = pow(x, cos(x));
        }
        return v;
    }
    else if (fabs(x) < EPSILON) {
        if (x > PI) {
            v = pow(fabs(cos(x)), x);
        }
        else {
            v = pow(x, cos(x));
        }
        return v;
    }
    else {
        puts("Ошибка! Введите корректное число.\n");
    }
    return v;
}

void tabulation_V(double xn, double k, double h)
{
    int choice;
    int peremennaya = 0;
    printf("Выберите вариант интервала:\n");
    printf("1. (Xn , Xk)\n");
    printf("2. [Xn , Xk)\n");
    printf("3. (Xn , Xk]\n");
    printf("4. [Xn , Xk]\n");
    scanf("%d", &choice);

    int dlina = (int)((k - xn) / h) + 1;
    double* tablista = (double*)malloc(dlina * sizeof(double));
    if (tablista == NULL) {
        return;
    }
    double* tablista_2 = (double*)malloc(dlina * sizeof(double));
    if (tablista_2 == NULL) {
        free(tablista);
        return;
    }
    if (choice == 1) {
        for (double i = xn + h; i < k; i = i + h) {
            tablista_2[peremennaya] = funcV(i);
            tablista[peremennaya] = i;
            peremennaya++;
        }
    }
    if (choice == 1) {
        for (double i = xn; i < k; i = i + h) {
            tablista_2[peremennaya] = funcV(i);
            tablista[peremennaya] = i;
            peremennaya++;
        }
    }
    if (choice == 1) {
        for (double i = xn + h; i <= k; i = i + h) {
            tablista_2[peremennaya] = funcV(i);
            tablista[peremennaya] = i;
            peremennaya++;
        }
    }
    if (choice == 1) {
        for (double i = xn; i <= k; i = i + h) {
            tablista_2[peremennaya] = funcV(i);
            tablista[peremennaya] = i;
            peremennaya++;
        }
    }
    printf("Значение Х ");
    for (int i = 0; i < dlina - 1; i++) {
        printf("%10.4lf ", tablista[i]);
    }
    printf("\n");
    printf("Значение F1(x) ");
    for (int i = 0; i < dlina - 1; i++) {
        printf("%6.4lf ", tablista_2[i]);
    }
    printf("\n");
    free(tablista);
    free(tablista_2);
}

void tabulation_Y(double xn, double k, double h)
{
    int choice;
    int peremennaya = 0;
    printf("Выберите вариант интервала:\n");
    printf("1. (Xn , Xk)\n");
    printf("2. [Xn , Xk)\n");
    printf("3. (Xn , Xk]\n");
    printf("4. [Xn , Xk]\n");
    scanf("%d", &choice);
    int dlina = (int)((k - xn) / h) + 1;
    double* tablista = (double*)malloc(dlina * sizeof(double));
    if (tablista == NULL) {
        return;
    }
    double* tablista_2 = (double*)malloc(dlina * sizeof(double));
    if (tablista_2 == NULL) {
        free(tablista);
        return;
    }
    if (choice == 1) {
        for (double i = xn + h; i < k; i = i + h) {
            tablista_2[peremennaya] = funcY(i);
            tablista[peremennaya] = i;
            peremennaya++;
        }
    }
    if (choice == 1) {
        for (double i = xn; i < k; i = i + h) {
            tablista_2[peremennaya] = funcY(i);
            tablista[peremennaya] = i;
            peremennaya++;
        }
    }
    if (choice == 1) {
        for (double i = xn + h; i <= k; i = i + h) {
            tablista_2[peremennaya] = funcY(i);
            tablista[peremennaya] = i;
            peremennaya++;
        }
    }
    if (choice == 1) {
        for (double i = xn; i <= k; i = i + h) {
            tablista_2[peremennaya] = funcY(i);
            tablista[peremennaya] = i;
            peremennaya++;
        }
    }
    printf("Значение Х ");
    for (int i = 0; i < dlina - 1; i++) {
        printf("%10.4lf ", tablista[i]);
    }
    printf("\n");
    printf("Значение F2(x) ");
    for (int i = 0; i < dlina - 1; i++) {
        printf("%6.4lf ", tablista_2[i]);
    }
    printf("\n");
    free(tablista);
    free(tablista_2);
}

void graph()
{
    int choice;
    double xn, xk, h;
    int num_points = 0;
    double* x;
    double* y;

    printf("Построение графика\n");
    printf("Выберите функцию:\n");
    printf("1. F2(x)\n");
    printf("2. F1(x)\n");
    scanf("%d", &choice);

    printf("Введите начальное значение x: ");
    xn = keybord_input();
    printf("Введите конечное значение x: ");
    xk = keybord_input();
    printf("Введите шаг h: ");
    h = keybord_input();

    num_points = (int)((xk - xn) / h) + 1;
    if (num_points > GRAPH_WIDTH) {
        num_points = GRAPH_WIDTH;
    }
    x = (double*)malloc(num_points * sizeof(double));
    y = (double*)malloc(num_points * sizeof(double));

    for (int i = 0; i < num_points; i++) {
        x[i] = xn + i * h;
        if (choice == 1) {
            y[i] = funcV(x[i]);
        }
        else {
            y[i] = funcY(x[i]);
        }
    }
    double ymin = y[0];
    double ymax = y[0];
    for (int i = 1; i < num_points; i++) {
        if (y[i] < ymin) ymin = y[i];
        if (y[i] > ymax) ymax = y[i];
    }
    if (fabs(ymax - ymin) < EPSILON) {
        ymin -= 1.0;
        ymax += 1.0;
    }

    int width = num_points;
    if (width > GRAPH_WIDTH) {
        width = GRAPH_WIDTH;
    }

    printf("\n");
    switch (choice) {
    case 1:
        printf("График функции F2(x):\n");
        printf("Диапазон X: [%.4f, %.4f], Диапазон Y: [%.4f, %.4f]\n\n", xn, xk, ymin, ymax);
        break;
    case 2:
        printf("График функции F1(x):\n");
        printf("Диапазон X: [%.4f, %.4f], Диапазон Y: [%.4f, %.4f]\n\n", xn, xk, ymin, ymax);
        break;
    }
    for (int row = GRAPH_HEIGHT; row >= 0; row--) {
        double y_level = ymin + (ymax - ymin) * row / GRAPH_HEIGHT;
        printf("%8.2f |", y_level);
        for (int col = 0; col < num_points; col++) {
            int point_row = (int)(((y[col] - ymin) / (ymax - ymin)) * GRAPH_HEIGHT);

            if (point_row == row) {
                printf("*");
            }
            else {

                int filled = 0;
                if (col > 0) {
                    int prev_row = (int)(((y[col - 1] - ymin) / (ymax - ymin)) * GRAPH_HEIGHT);
                    int min_r = (prev_row < point_row) ? prev_row : point_row;
                    int max_r = (prev_row > point_row) ? prev_row : point_row;
                    if (row >= min_r && row <= max_r) {
                        printf(".");
                        filled = 1;
                    }
                }
                if (!filled) {
                    int zero_row = (int)(((0.0 - ymin) / (ymax - ymin)) * GRAPH_HEIGHT);
                    if (zero_row == row && zero_row >= 0 && zero_row <= GRAPH_HEIGHT) {
                        printf("-");
                    }
                    else {
                        printf(" ");
                    }
                }
            }
        }
        printf("\n");
    }
    printf("         +");
    for (int col = 0; col < num_points; col++) {
        printf("-");
    }
    printf("\n");

    printf("         ");
    printf("%.2f", xn);
    for (int i = 0; i < num_points - 2; i++) {
        printf(" ");
    }
    if (num_points > 1) {
        printf("%.2f", xk);
    }
    printf("\n");

    free(x);
    free(y);
}

void fix_x_calc()
{
    int choicee;
    double massiv_x[2];
    double massiv_funcV[2];
    double massiv_funcY[2];

    printf("Выберите функцию\n");
    printf("1. V(x)\n");
    printf("2. Y(x)\n");
    scanf("%d", &choicee);
    switch (choicee) {
    case 1:
        printf("Введите 2 значения х\n");
        for (int i = 0; i <= 1; i++) {
            massiv_x[i] = keybord_input();
            massiv_funcV[i] = funcV(massiv_x[i]);
        }
        printf("Значение Х ");
        for (int i = 0; i < 2; i++) {
            printf("%10.4lf ", massiv_x[i]);
        }
        printf("\n");
        printf("Значение F2(x) ");
        for (int i = 0; i < 2; i++) {
            printf("%6.4lf ", massiv_funcV[i]);
        }
        printf("\n");
        break;
    case 2:
        printf("Введите 2 значения х\n");
        for (int i = 0; i < 2; i++) {
            massiv_x[i] = keybord_input();
            massiv_funcY[i] = funcY(massiv_x[i]);
        }
        printf("Значение Х ");
        for (int i = 0; i < 2; i++) {
            printf("%10.4lf ", massiv_x[i]);
        }
        printf("\n");
        printf("Значение F2(x) ");
        for (int i = 0; i < 2; i++) {
            printf("%6.4lf ", massiv_funcY[i]);
        }
        printf("\n");
        break;
    }
}

void h_x_calc()
{
    int choice;
    double massivv_x[10];
    double massivv_funcV[10];
    double massivv_funcY[10];
    double xmin = 0;
    double dx = 0;

    printf("Выберите функцию\n");
    printf("1. V(x)\n");
    printf("2. Y(x)\n");
    scanf("%d", &choice);
    switch (choice) {
    case 1:
        printf("Введите xmin и dx\n");
        xmin = keybord_input();
        dx = keybord_input();
        massivv_x[0] = xmin;
        for (int i = 1; i < n; i++)
            massivv_x[i] = massivv_x[i - 1] + dx;
        for (int i = 0; i < n; i++)
            massivv_funcV[i] = funcV(massivv_x[i]);

        printf("Значение Х ");
        for (int i = 0; i < n; i++) {
            printf("%10.4lf ", massivv_x[i]);
        }
        printf("\n");
        printf("Значение F(x) ");
        for (int i = 0; i < n; i++) {
            printf("%6.4lf ", massivv_funcV[i]);
        }
        printf("\n");
        break;
    case 2:
        printf("Введите xmin и dx\n");
        xmin = keybord_input();
        dx = keybord_input();
        massivv_x[0] = xmin;
        for (int i = 1; i < n; i++)
            massivv_x[i] = massivv_x[i - 1] + dx;
        for (int i = 0; i < n; i++)
            massivv_funcY[i] = funcY(massivv_x[i]);
        printf("Значение Х ");
        for (int i = 0; i < n; i++) {
            printf("%10.4lf ", massivv_x[i]);
        }
        printf("\n");
        printf("Значение F(x) ");
        for (int i = 0; i < n; i++) {
            printf("%6.4lf ", massivv_funcY[i]);
        }
        printf("\n");
        break;
    }
}

double rand_double(double min, double max) {
    double t = (double)rand() / (double)RAND_MAX;
    return min + t * (max - min);
}

void n_x_calc()
{
    int choice;
    double xmin = 0;
    double nh = 0;
    double xmax = 0;

    printf("Выберите функцию\n");
    printf("1. V(x)\n");
    printf("2. Y(x)\n");
    scanf("%d", &choice);
    switch (choice) {
    case 1:
        printf("Введите xmin, xmax и количество значений для расчета\n");
        xmin = keybord_input();
        xmax = keybord_input();
        nh = keybord_input();
        double* massiv_x = (double*)malloc((int)nh * sizeof(double));
        if (massiv_x == NULL) {
            return;
        }
        double* massiv_V = (double*)malloc((int)nh * sizeof(double));
        if (massiv_V == NULL) {
            free(massiv_x);
            return;
        }
        for (int i = 0; i < (int)nh; i++)
            massiv_x[i] = rand_double(xmin, xmax);
        for (int i = 0; i < (int)nh; i++)
            massiv_V[i] = funcV(massiv_x[i]);

        printf("Значение Х ");
        for (int i = 0; i < (int)nh; i++) {
            printf("%10.4lf ", massiv_x[i]);
        }
        printf("\n");
        printf("Значение F(x) ");
        for (int i = 0; i < (int)nh; i++) {
            printf("%6.4lf ", massiv_V[i]);
        }
        printf("\n");
        free(massiv_x);
        free(massiv_V);
        break;
    case 2:
        printf("Введите xmin, xmax и количество значений для расчета\n");
        xmin = keybord_input();
        xmax = keybord_input();
        nh = keybord_input();
        double* massivv_x = (double*)malloc((int)nh * sizeof(double));
        if (massivv_x == NULL) {
            return;
        }
        double* massiv_Y = (double*)malloc((int)nh * sizeof(double));
        if (massiv_Y == NULL) {
            free(massivv_x);
            return;
        }
        for (int i = 0; i < (int)nh; i++)
            massivv_x[i] = rand_double(xmin, xmax);
        for (int i = 0; i < (int)nh; i++)
            massiv_Y[i] = funcY(massivv_x[i]);

        printf("Значение Х ");
        for (int i = 0; i < (int)nh; i++) {
            printf("%10.4lf ", massivv_x[i]);
        }
        printf("\n");
        printf("Значение F(x) ");
        for (int i = 0; i < (int)nh; i++) {
            printf("%6.4lf ", massiv_Y[i]);
        }
        printf("\n");
        free(massivv_x);
        free(massiv_Y);
        break;
    }
}

void read_file_V()
{
    FILE* file = fopen("txt.txt", "r");
    if (file != NULL) {
        double x;
        while (fscanf(file, "%lf", &x) == 1) {
            printf("Прочитано число: %lf\n", x);
            printf("Расчет для функции: %lf\n", funcV(x));
        }
        fclose(file);
    }
    else {
        printf("Ошибка: файл не найден.\n");
    }
}

void read_file_Y()
{
    FILE* file = fopen("txt.txt", "r");
    if (file != NULL) {
        double x;
        while (fscanf(file, "%lf", &x) == 1) {
            printf("Прочитано число: %lf\n", x);
            printf("Расчет для функции: %lf\n", funcY(x));
        }
        fclose(file);
    }
    else {
        printf("Ошибка: файл не найден.\n");
    }
}

void write_V()
{
    FILE* file = fopen("txt.txt", "r");
    FILE* file2 = fopen("txt2.txt", "w");
    if (file != NULL && file2 != NULL) {
        double x;
        while (fscanf(file, "%lf", &x) == 1) {
            fprintf(file2, "%lf ", funcV(x));
        }
    }
    if (file) fclose(file);
    if (file2) {
        fclose(file2);
        printf("Файл закрыт.\n");
    }
}

void write_Y()
{
    FILE* file = fopen("txt.txt", "r");
    FILE* file2 = fopen("txt3.txt", "w");
    if (file != NULL && file2 != NULL) {
        double x;
        while (fscanf(file, "%lf", &x) == 1) {
            fprintf(file2, "%lf ", funcY(x));
        }
    }
    if (file) fclose(file);
    if (file2) {
        fclose(file2);
        printf("Файл закрыт.\n");
    }
}

double maximum()
{
    double t;
    double max = -1e308;
    FILE* file2 = fopen("txt3.txt", "r");
    if (file2 == NULL) {
        printf("Ошибка: файл не найден.\n");
        return 0;
    }
    int found = 0;
    while (fscanf(file2, "%lf", &t) == 1) {
        if (t > max) {
            max = t;
        }
        found = 1;
    }
    fclose(file2);
    if (!found) {
        printf("Файл пуст.\n");
        return 0;
    }
    return max;
}

double find()
{
    double t;
    puts("Введите искомое значение:");
    double x = keybord_input();
    FILE* file2 = fopen("txt3.txt", "r");
    if (file2 == NULL) {
        printf("Ошибка: файл не найден.\n");
        return 0;
    }
    while (fscanf(file2, "%lf", &t) == 1) {
        if ((x - eps) <= t && t < (x + eps)) {
            fclose(file2);
            return t;
        }
    }
    fclose(file2);
    printf("Значение не найдено.\n");
    return 0;
}

int main()
{
    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    int choice;
    double x = 0;
    double xn = 0;
    double k = 0;
    double h = 0;

    printf("=== Меню ===\n");
    printf("1.  Вычислить V(x)\n");
    printf("2.  Вычислить Y(x)\n");
    printf("3.  Табуляция функции V(x)\n");
    printf("4.  Табуляция функции Y(x)\n");
    printf("5.  Построение графика\n");
    printf("6.  Расчет по заданному набору значений функции\n");
    printf("7.  Расчет 10 значений функций от xmin с шагом dx\n");
    printf("8.  Расчет произвольных значений в заданном интервале\n");
    printf("9.  Чтение из файла для функции V\n");
    printf("10. Чтение из файла для функции Y\n");
    printf("11. Вывод таблицы в файл для функции V\n");
    printf("12. Вывод таблицы в файл для функции Y\n");
    printf("13. Вывод максимального значения\n");
    printf("14. Поиск значения аргумента\n");
    printf("Ваш выбор: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
        printf("Введите х\n");
        x = keybord_input();
        printf("%lf\n", funcV(x));
        break;
    case 2:
        printf("Введите х\n");
        x = keybord_input();
        printf("%lf\n", funcY(x));
        break;
    case 3:
        printf("Введите х начальное\n");
        xn = keybord_input();
        printf("Введите х конечное\n");
        k = keybord_input();
        printf("Введите шаг\n");
        h = keybord_input();
        tabulation_V(xn, k, h);
        break;
    case 4:
        printf("Введите х начальное\n");
        xn = keybord_input();
        printf("Введите х конечное\n");
        k = keybord_input();
        printf("Введите шаг\n");
        h = keybord_input();
        tabulation_Y(xn, k, h);
        break;
    case 5:
        graph();
        break;
    case 6:
        fix_x_calc();
        break;
    case 7:
        h_x_calc();
        break;
    case 8:
        n_x_calc();
        break;
    case 9:
        read_file_V();
        break;
    case 10:
        read_file_Y();
        break;
    case 11:
        write_V();
        break;
    case 12:
        write_Y();
        break;
    case 13:
        printf("Максимальное значение: %lf\n", maximum());
        break;
    case 14:
        printf("Результат поиска: %lf\n", find());
        break;
    default:
        printf("Неверный выбор.\n");
    }

    return 0;
}
