#define _CRT_SECURE_NO_DEPRECATE

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EPSILON 1e-9
#define n 10
#define eps 0.01
#define GRAPH_HEIGHT 20
#define GRAPH_WIDTH 60

double keybord_input();
int odz(double x, char p);
double funcY(double x);
double funcV(double x);
int tabulation(char l);
int graph();
int fix_x_calc();
int h_x_calc();
double rand_double(double min, double max);
int n_x_calc();
int count_numbers(const char* s);
int read_file_V();
int read_file_Y();
int write_file(char f);
double maximum();
double find();
int idz();


double keybord_input()
{
    double x = 0;
    if (scanf("%lf", &x) != 1) {
        printf("Ошибка! Введите корректное число.\n");
    }
    return x;
}

int odz(double x, char p)
{
    if (p == 'V') {
        if (x <= 0)
            return 0;
    }
    if (p == 'Y') {
        if (x == 0)
            return 0;
    }
    return 1;
}
double funcY(double x)
{
    double y = 0;
   
        y = cos(2.0 / x) - 2.0 * sin(1.0 / x) + (1.0 / x);
        return y;
}

double funcV(double x)
{
    double v = 0;
    
        if (x > PI) {
            v = pow(fabs(cos(x)), x);
        }
        else {
            v = pow(x, cos(x));
        }
        return v;
    
}

int tabulation(char l)
{
    int choice = 0;
    int peremennaya = 0;
    double xn = 0;
    double k = 0;
    double h = 0;
    int f = 0;
    do {
        printf("Выберите вариант интервала:\n");
        printf("1. (Xn , Xk)\n");
        printf("2. [Xn , Xk)\n");
        printf("3. (Xn , Xk]\n");
        printf("4. [Xn , Xk]\n");
        scanf("%d", &choice);
        if (!(choice == 1 || choice == 2 || choice == 3 || choice == 4)) {
            printf("Неверный выбор\n");
        }
    } while (!(choice == 1 || choice == 2 || choice == 3 || choice == 4));

    do {
        printf("Введите х начальное\n");
        xn = keybord_input();
        printf("Введите х конечное\n");
        k = keybord_input();
        printf("Введите шаг\n");
        do {
            h = keybord_input();
            if (h == 0) {
                puts("Введено неверное значение");
            }
        } while (h == 0);

        if (choice == 1) {
            if (((k - h) - (xn + h)) < 0) {
                puts("Введены недопустимые границы интервала.");
            }
            else {
                f = 1;
            }
        }
        if (choice == 2) {
            if (((k - h) - xn) < 0) {
                puts("Введены недопустимые границы интервала.");
            }
            else {
                f = 1;
            }
        }
        if (choice == 3) {
            if ((k - (xn + h)) < 0) {
                puts("Введены недопустимые границы интервала.");
            }
            else {
                f = 1;
            }
        }
        if (choice == 4) {
            if ((k - xn) < 0) {
                puts("Введены недопустимые границы интервала.");
            }
            else {
                f = 1;
            }
        }
    } while (f != 1);

    int dlina = (int)((k - xn) / h + EPSILON) + 1;
    double* tablista = (double*)malloc(dlina * sizeof(double));
    if (tablista == NULL) {
        return 1;
    }
    double* tablista_2 = (double*)malloc(dlina * sizeof(double));
    if (tablista_2 == NULL) {
        free(tablista);
        return 1;
    }
    if (l == 'V') {
        if (choice == 1) {
            for (double i = xn + h; i < k; i = i + h) {
                if (odz(i, 'V') == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", i);
                }
                else {
                    tablista_2[peremennaya] = funcV(i);

                    tablista[peremennaya] = i;
                    peremennaya++;
                }
            }
        }
        if (choice == 2) {
            for (double i = xn; i < k; i = i + h) {
                if (odz(i, 'V') == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", i);
                }
                else {
                    tablista_2[peremennaya] = funcV(i);

                    tablista[peremennaya] = i;
                    peremennaya++;
                }
            }
        }
        if (choice == 3) {
            for (double i = xn + h; i <= k; i = i + h) {
                if (odz(i, 'V') == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", i);
                }
                else {
                    tablista_2[peremennaya] = funcV(i);

                    tablista[peremennaya] = i;
                    peremennaya++;
                }
            }
        }
        if (choice == 4) {
            for (double i = xn; i <= k + EPSILON; i = i + h) {
                if (odz(i, 'V') == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", i);
                }
                else {
                    tablista_2[peremennaya] = funcV(i);

                    tablista[peremennaya] = i;
                    peremennaya++;
                }
            }
        }
    }
    if (l == 'Y') {
        if (choice == 1) {
            for (double i = xn + h; i < k; i = i + h) {
                if (odz(i, 'Y') == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", i);
                }
                else {
                    tablista_2[peremennaya] = funcY(i);

                    tablista[peremennaya] = i;
                    peremennaya++;
                }
            }
        }
        if (choice == 2) {
            for (double i = xn; i < k; i = i + h) {
                if (odz(i, 'Y') == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", i);
                }
                else {
                    tablista_2[peremennaya] = funcY(i);

                    tablista[peremennaya] = i;
                    peremennaya++;
                }
            }
        }
        if (choice == 3) {
            for (double i = xn + h; i <= k; i = i + h) {
                if (odz(i, 'Y') == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", i);
                }
                else {
                    tablista_2[peremennaya] = funcY(i);

                    tablista[peremennaya] = i;
                    peremennaya++;
                }
            }
        }
        if (choice == 4) {
            for (double i = xn; i <= k + EPSILON; i = i + h) {
                if (odz(i, 'Y') == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", i);
                }
                else {
                    tablista_2[peremennaya] = funcY(i);

                    tablista[peremennaya] = i;
                    peremennaya++;
                }
            }
        }
    }
    printf("Значение Х ");
    for (int i = 0; i < peremennaya; i++) {
        printf("%10.4lf ", tablista[i]);
    }
    printf("\n");
    if (l == 'V') {
        printf("Значение F1(x) ");
    }
    if (l == 'Y') {
        printf("Значение F2(x) ");
    }
    for (int i = 0; i < peremennaya; i++) {
        printf("%6.4lf ", tablista_2[i]);
    }
    printf("\n");
    free(tablista);
    free(tablista_2);
    return 0;
}

int graph()
{
    int choice;
    double xn, xk, h;
    int num_points = 0;
    double* x = NULL;
    double* y = NULL;
    int* valid = NULL; 

    printf("Построение графика\n");
    printf("Выберите функцию:\n");
    printf("1. F1(x) (V)\n");
    printf("2. F2(x) (Y)\n");

    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Неверный выбор функции.\n");
        return 1;
    }

    printf("Введите начальное значение x: ");
    xn = keybord_input();
    printf("Введите конечное значение x: ");
    xk = keybord_input();
    printf("Введите шаг h: ");
    h = keybord_input();

    if (h <= 0) {
        printf("Ошибка: Шаг h должен быть больше 0.\n");
        return 1;
    }
    if (xn >= xk) {
        printf("Ошибка: Начальное значение x должно быть строго меньше конечного.\n");
        return 1;
    }

    num_points = (int)((xk - xn) / h) + 1;

    if (num_points > GRAPH_WIDTH) {
        num_points = GRAPH_WIDTH;
        h = (xk - xn) / (num_points - 1);
    }

    x = (double*)malloc(num_points * sizeof(double));
    y = (double*)malloc(num_points * sizeof(double));
    valid = (int*)calloc(num_points, sizeof(int)); 

    if (x == NULL || y == NULL || valid == NULL) {
        printf("Ошибка выделения памяти.\n");
        if (x) free(x);
        if (y) free(y);
        if (valid) free(valid);
        return 1;
    }

    for (int i = 0; i < num_points; i++) {
        x[i] = xn + i * h;
        if (choice == 1) {
            if (odz(x[i], 'V')) { 
                y[i] = funcV(x[i]);
                valid[i] = 1;
            }
        }
        else {
            if (odz(x[i], 'Y')) { 
                y[i] = funcY(x[i]); 
                valid[i] = 1;
            }
        }
    }

    double ymin = 1e308;
    double ymax = -1e308;
    int found_valid = 0;

    for (int i = 0; i < num_points; i++) {
        if (valid[i]) {
            if (y[i] < ymin) ymin = y[i];
            if (y[i] > ymax) ymax = y[i];
            found_valid = 1;
        }
    }

    if (!found_valid) {
        printf("На заданном интервале нет точек, принадлежащих ОДЗ.\n");
        free(x); free(y); free(valid);
        return 1;
    }

    if (fabs(ymax - ymin) < EPSILON) {
        ymin -= 1.0;
        ymax += 1.0;
    }

    printf("\n");
    if (choice == 1) printf("График функции F1(x) (V):\n");
    else printf("График функции F2(x) (Y):\n");

    printf("Диапазон X: [%.4f, %.4f], Диапазон Y: [%.4f, %.4f]\n", xn, xk, ymin, ymax);
    printf("Итоговый шаг: %.4f (точек: %d)\n\n", h, num_points);

    int zero_row = -1;
    if (ymin <= 0.0 && ymax >= 0.0) {
        zero_row = (int)(((0.0 - ymin) / (ymax - ymin)) * GRAPH_HEIGHT);
    }

    for (int row = GRAPH_HEIGHT; row >= 0; row--) {
        double y_level = ymin + (ymax - ymin) * row / GRAPH_HEIGHT;
        printf("%8.2f |", y_level);

        for (int col = 0; col < num_points; col++) {
            int drawn = 0;

            if (valid[col]) {
                int point_row = (int)(((y[col] - ymin) / (ymax - ymin)) * GRAPH_HEIGHT);
                if (point_row > GRAPH_HEIGHT) point_row = GRAPH_HEIGHT;
                if (point_row < 0) point_row = 0;

                if (point_row == row) {
                    printf("*");
                    drawn = 1;
                }
                else if (col > 0 && valid[col - 1]) {
                    int prev_row = (int)(((y[col - 1] - ymin) / (ymax - ymin)) * GRAPH_HEIGHT);
                    if (prev_row > GRAPH_HEIGHT) prev_row = GRAPH_HEIGHT;
                    if (prev_row < 0) prev_row = 0;

                    int min_r = (prev_row < point_row) ? prev_row : point_row;
                    int max_r = (prev_row > point_row) ? prev_row : point_row;

                    if (row >= min_r && row <= max_r) {
                        printf(".");
                        drawn = 1;
                    }
                }
            }

            if (!drawn) {
                if (zero_row == row) {
                    printf("-");
                }
                else {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }

    printf("         +");
    for (int col = 0; col < num_points; col++) {
        printf("-");
    }
    printf(">\n");

    printf("         ");
    printf("%.2f", xn);

    int spaces_needed = num_points - 4;
    if (spaces_needed < 0) spaces_needed = 0;
    for (int i = 0; i < spaces_needed; i++) {
        printf(" ");
    }
    if (num_points > 1) {
        printf("%.2f", xk);
    }
    printf("\n");
    free(x);
    free(y);
    free(valid);
    return 0;
}
int fix_x_calc()
{
    int choicee;
    int i = 0;
    double k = 0;
    puts("Введите количество значения аргументов х:");
    int x = keybord_input();
    double* massiv_x = (double*)malloc((int)x * sizeof(double));
    if (massiv_x == NULL) {
        return 1;
    }
    double* massiv_funcV = (double*)malloc((int)x * sizeof(double));
    if (massiv_funcV == NULL) {
        return 1;
    }
    double* massiv_funcY = (double*)malloc((int)x * sizeof(double));
    if (massiv_funcY == NULL) {
        return 1;
    }

    printf("Выберите функцию\n");
    printf("1. V(x)\n");
    printf("2. Y(x)\n");
    scanf("%d", &choicee);
    switch (choicee) {
    case 1:
        printf("Введите %d значения х\n", x);
        while (i < x) {
            k = keybord_input();
            if (odz(k, 'V') == 0) {
                printf("Значение функции F(x) при значении x = %lf не определено\n", k);
            }
            else {
                massiv_funcV[i] = funcV(k);
                massiv_x[i] = k;
                i++;
            }
        }
        printf("Значение Х ");
        for (int i = 0; i < x; i++) {
            printf("%10.4lf ", massiv_x[i]);
        }
        printf("\n");
        printf("Значение F2(x) ");
        for (int i = 0; i < x; i++) {
            printf("%6.4lf ", massiv_funcV[i]);
        }
        printf("\n");
        break;
    case 2:
        printf("Введите %d значения х\n", x);
        while (i < x) {
            k = keybord_input();
            if (odz(k, 'Y') == 0) {
                printf("Значение функции F(x) при значении x = %lf не определено\n", k);
            }
            else {
                massiv_funcY[i] = funcY(k);
                massiv_x[i] = k;
                i++;
            }
        }
        printf("Значение Х ");
        for (int i = 0; i < x; i++) {
            printf("%10.4lf ", massiv_x[i]);
        }
        printf("\n");
        printf("Значение F2(x) ");
        for (int i = 0; i < x; i++) {
            printf("%6.4lf ", massiv_funcY[i]);
        }
        printf("\n");
        break;
    }
    return 0;
}

int h_x_calc()
{
    int choice;
    double massivv_x[10];
    double massivv_funcV[10];
    double massivv_funcY[10];
    double xmin = 0;
    double dx = 0;
    int i = 0;
    int count = 0;
    double k = 0;

    printf("Выберите функцию\n");
    printf("1. V(x)\n");
    printf("2. Y(x)\n");
    scanf("%d", &choice);
    switch (choice) {
    case 1:
        printf("Введите xmin и dx\n");
        xmin = keybord_input();
        do {
            dx = keybord_input();
            if (dx == 0) {
                puts("Введено неверное значение");
            }
        } while (dx == 0);
        k = xmin;
        while (i < n) {
            if (odz(k, 'V') == 0) {
                printf("Значение функции F(x) при значении x = %lf не определено\n", k);
            }
            else {
                massivv_x[count] = k;
                massivv_funcV[count] = funcV(massivv_x[count]);
                count++;
            }
            i++;
            k += dx;
        }

        printf("Значение Х ");
        for (int i = 0; i < count; i++) {
            printf("%10.4lf ", massivv_x[i]);
        }
        printf("\n");
        printf("Значение F(x) ");
        for (int i = 0; i < count; i++) {
            printf("%6.4lf ", massivv_funcV[i]);
        }
        printf("\n");
        break;
    case 2:
        printf("Введите xmin и dx\n");
        xmin = keybord_input();
        do {
            dx = keybord_input();
            if (dx == 0) {
                puts("Введено неверное значение");
            }
        } while (dx == 0);
        k = xmin;
        while (i < n) {
            if (odz(k, 'Y') == 0) {
                printf("Значение функции F(x) при значении x = %lf не определено\n", k);
            }
            else {
                massivv_x[count] = k;
                massivv_funcY[count] = funcY(massivv_x[count]);
                count++;
            }
            i++;
            k += dx;
        }
        printf("Значение Х ");
        for (int i = 0; i < count; i++) {
            printf("%10.4lf ", massivv_x[i]);
        }
        printf("\n");
        printf("Значение F(x) ");
        for (int i = 0; i < count; i++) {
            printf("%6.4lf ", massivv_funcY[i]);
        }
        printf("\n");
        break;
    }
    return 0;
}

double rand_double(double min, double max) {
    srand(time(NULL));
    double t = (double)rand() / (double)RAND_MAX;
    return min + t * (max - min);
}

int n_x_calc()
{
    int choice;
    double xmin = 0;
    int nh = 0;
    double xmax = 0;
    int f = 0;
    double tmp = 0;
    int cnt = 0;
    int i = 0;

    printf("Выберите функцию\n");
    printf("1. V(x)\n");
    printf("2. Y(x)\n");
    scanf("%d", &choice);
    switch (choice) {
    case 1:
        printf("Введите xmin, xmax и количество значений для расчета\n");
        xmin = keybord_input();
        xmax = keybord_input();
        do {
            nh = keybord_input();
            if (nh > 0) {
                f = 1;
            }
            else {
                printf("Введено некорректное значение, введите другое!\n");
            }
        } while (f == 0);
        double* massiv_x = (double*)malloc((int)nh * sizeof(double));
        if (massiv_x == NULL) {
            return 1;
        }
        double* massiv_V = (double*)malloc((int)nh * sizeof(double));
        if (massiv_V == NULL) {
            free(massiv_x);
            return 1;
        }
        while (cnt != nh) {
            tmp = rand_double(xmin, xmax);
            if (odz(tmp, 'V') == 0) {
                  printf("Значение функции F(x) при значении x = %lf не определено\n", tmp);
            }
            else {
                if (tmp != xmin || tmp != xmax) {
                    massiv_x[cnt] = tmp;
                    cnt++;
                }
            }
        }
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
        do {
            nh = keybord_input();
            if (nh > 0) {
                f = 1;
            }
            else {
                printf("Введено некорректное значение, введите другое!\n");
            }
        } while (f == 0);
        double* massivv_x = (double*)malloc((int)nh * sizeof(double));
        if (massivv_x == NULL) {
            return 1;
        }
        double* massiv_Y = (double*)malloc((int)nh * sizeof(double));
        if (massiv_Y == NULL) {
            free(massivv_x);
            return 1;
        }
        while (cnt != nh) {
            tmp = rand_double(xmin, xmax);
            if (odz(tmp, 'Y') == 0) {
                printf("Значение функции F(x) при значении x = %lf не определено\n", tmp);
            }
            else {
                if (tmp != xmin || tmp != xmax) {
                    massivv_x[cnt] = tmp;
                    cnt++;
                }
            }
        }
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
    return 0;
}
int count_numbers(const char *s) {
    int cnt = 0;
    int cnt_simbol;
    double tmp;
    const char* p = s;
    while (sscanf(p, "%lf%n", &tmp, &cnt_simbol) == 1) {
        cnt++;
        p += cnt_simbol;
    }
    return cnt;
}

int read_file_V()
{
    char line[4096];
    int cnt_simbol;
    int i = 0;
    FILE* file = fopen("txt.txt", "r");
    if (file != NULL) {
        if (!fgets(line, sizeof line, file)) { fclose(file); return 1; }
        int cnt = count_numbers(line);
        if (cnt == 0) {
            printf("Аргументов не найдено\n");
            return 1;
        }
        double* args = malloc(cnt * sizeof * args);
        if (args == NULL) {
            return 1;
        }
        const char* p = line;
        while (i < cnt && sscanf(p, "%lf%n", &args[i], &cnt_simbol) == 1) {
            i++;
            p += cnt_simbol;
        }
        double x;
        for (int j = 0; j < cnt; j++) {
            x = args[j];
           
                if (odz(x, 'V') == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", x);
                }
                else {
                    printf("Прочитано число: %lf\n", x);
                    printf("Расчет для функции: %lf\n", funcV(x));
                }
            }
            fclose(file);
        
    }
        else {
            printf("Ошибка: файл не найден.\n");
        }
        return 0;
    }

int read_file_Y()
{
    char line[4096];
    int cnt_simbol;
    int i = 0;
    FILE* file = fopen("txt.txt", "r");
    if (file != NULL) {
        if (!fgets(line, sizeof line, file)) { fclose(file); return 1; }
        int cnt = count_numbers(line);
        if (cnt == 0) {
            printf("Аргументов не найдено\n");
            return 1;
        }

        double* args = malloc(cnt * sizeof * args);
        if (args == NULL) {
            return 1;
        }
        const char* p = line;
        while (i < cnt && sscanf(p, "%lf%n", &args[i], &cnt_simbol) == 1) {
            i++;
            p += cnt_simbol;
        }
        double x;
        for (int j = 0; j < cnt; j++) {
            x = args[j]; 
            if (odz(x, 'Y') == 0) {
                printf("Значение функции F(x) при значении x = %lf не определено\n", x);
            }
            else {
                printf("Прочитано число: %lf\n", x);
                printf("Расчет для функции: %lf\n", funcY(x));
            }
        }
        fclose(file);
    }
    else {
        printf("Ошибка: файл не найден.\n");
    }
    return 0;
}

int write_file(char f)
{
    double x=0;
    int i = 0;
    int cnt_simbol;
    char line[4096];
    FILE* file = fopen("txt.txt", "r+");
    if (!fgets(line, sizeof line, file)) { fclose(file); return 1; }
    int cnt = count_numbers(line);
    if (cnt == 0) {
        printf("Аргументов не найдено\n");
        return 1;
    }
    long first_line_len = ftell(file);
    if (first_line_len == -1) {
        fclose(file);
        return 1;
    }
    
    double* args = malloc(cnt * sizeof * args);
    if (args == NULL) {
        return 1;
    }
    const char* p = line;
    while (i < cnt && sscanf(p, "%lf%n", &args[i], &cnt_simbol) == 1) {
        i++;
        p += cnt_simbol;
    }
    if (fseek(file, first_line_len, SEEK_SET) != 0) {
        fclose(file);
        return 1;
    }
    for (int j = 0; j < cnt; j++ ) { 
        x = args[j];
        
            if (f == 'Y') {
                if (odz(x, f) == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", x);
                }
                else {
                    fprintf(file, "%lf ", funcY(x));
                }
        }
       
            if (f == 'V') {
                if (odz(x, f) == 0) {
                    printf("Значение функции F(x) при значении x = %lf не определено\n", x);
                }
                else {
                    fprintf(file, "%lf ", funcV(x));
                }
        }
        }
    if (file) {
        fclose(file);
        printf("Файл закрыт.\n");
    }
    return 0;
}

double maximum()
{
    double t;
    double max = -1e308;
    FILE* file2 = fopen("txt3.txt", "r");
    if (file2 == NULL) {
        printf("Ошибка: файл не найден.\n");
    }
    int found = 0;
    while (fscanf(file2, "%lf", &t) == 1) {
        if (t > max) {
            max = t;
        }
        found = 1;
    }
    fclose(file2);
    if (found==0) {
        printf("Файл пуст.\n");
    }
    return max;
}

double find()
{
    double t=0;
    char line[4096];
    int cnt_simbol;
    int i = 0;
    int j = 0;
    int f = 0;
    puts("Введите искомое значение:");
    double x = keybord_input();
    FILE* file = fopen("txt.txt", "r");
    if (file == NULL) {
        printf("Ошибка: файл не найден.\n");
        return 0;
    } 
    if (!fgets(line, sizeof line, file)) { fclose(file); return 1; }
    int cnt = count_numbers(line);
    if (cnt == 0) {
        printf("Аргументов не найдено\n");
        return 1;
    }
    long first_line_len = ftell(file);
    if (first_line_len == -1) {
        fclose(file);
        return 1;
    }
    double* args = malloc(cnt * sizeof * args);
    if (args == NULL) {
        return 1;
    }
    const char* p = line;
    while (i < cnt && sscanf(p, "%lf%n", &args[i], &cnt_simbol) == 1) {
        i++;
        p += cnt_simbol;
    }
    if (fseek(file, first_line_len, SEEK_SET) != 0) {
        fclose(file);
        return 1;
    }
    cnt_simbol = 0;
    i = 0;
    if (!fgets(line, sizeof line, file)) { fclose(file); return 1; }

    double* func_val = malloc(cnt * sizeof * func_val);
    if (func_val == NULL) {
        return 1;
    }
    p = line;
    while (i < cnt && sscanf(p, "%lf%n", &func_val[i], &cnt_simbol) == 1) {
        i++;
        p += cnt_simbol;
    }
    for (int g=0; g<cnt; g++) {
        if ((x - eps) <= func_val[g] && func_val[g] < (x + eps)) {
            t=args[g];
            f = 1;
            break;
        }

    }
    if (f == 1) {
        printf("Результат поиска: %lf", t);
    }
    else {
        printf("Значение не найдено.\n");
    }
    fclose(file);
    return 0;
}
int idz()
{
    double tmp = 0;
    puts("Введите количество элементов массива");
    int k = keybord_input();
    double* mass = (double*)malloc((int)k * sizeof(double));
    if (mass == NULL) {
        return 1;
    }
    double* mass1 = (double*)malloc((int)k * sizeof(double));
    if (mass1 == NULL) {
        return 1;
    }
    puts("Введите значение элементов массива");
    for (int j = 0; j < k; j++) {
        mass[j] = keybord_input();
    }
    for (int i = 0; i < k; i++) {
        if (k == 1) {
            mass1[i] = mass[i];
        }
        else if (i - 1 < 0) {
            if (mass[i] < mass[i + 1]) {
                mass1[i] = mass[i];
            }
            else {
                mass1[i] = mass[i + 1];
            }
           
        }
        else if (i + 1 == k) {
            if (mass[i-1] < mass[i]) {
                mass1[i] = mass[i-1];
            }
            else {
                mass1[i] = mass[i];
            }
        }
        else {
            tmp = mass[i];
            if (mass[i - 1] < tmp) {
                tmp = mass[i - 1];
            }
            if (tmp < mass[i + 1]) {
                mass1[i] = tmp;
            }
            else {
                mass1[i] = mass[i + 1];
            }
        }
    }
    for (int g = 0; g < k; g++) {
        printf("%4.6lf ", mass1[g]);
    }
}

int main()
{
    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    int choice;
    double x = 0;
    double xn = 0;
    double k = 0;
    double h = 0;
    do {
        puts(" ");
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
        printf("15. ИДЗ\n");
        printf("0. Выход\n");
        printf("Ваш выбор: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Введите х\n");
            x = keybord_input();
            if (odz(x, 'V') == 0) {
                printf("Значение функции F(x) при значении x = %lf не определено\n", x);
            }
            else {
                printf("%lf\n", funcV(x));
            }
            break;
        case 2:
            printf("Введите х\n");
            x = keybord_input();
            if (odz(x, 'Y') == 0) {
                printf("Значение функции F(x) при значении x = %lf не определено\n", x);
            }
            else {
                printf("%lf\n", funcY(x));
            }
            break;
        case 3:
            tabulation('V');
            break;
        case 4:
            tabulation('Y');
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
            write_file('V');
            break;
        case 12:
            write_file('Y');
            break;
        case 13:
            printf("Максимальное значение: %lf\n", maximum());
            break;
        case 14:
            find();
            break;
        case 15:
            idz();
            break;
        case 0:
            break;
        default:
            printf("Неверный выбор.\n");
        }
    } while (choice != 0);
    return 0;
}
