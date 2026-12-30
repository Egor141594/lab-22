#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define NOMINMAX
#include <windows.h>
#include <math.h>

typedef double (*TFun)(double);

double S(double x)
{
    if (x == -1) return NAN;
    double t = (x-1)/(x+1);
    return t + pow(t,3)/3 + pow(t,5)/5 + pow(t,7)/7;
}

double V(double x)
{
    if (x < 0) return exp(cos(x));
    if (x <= 1) return -2*x;
    double a = x*x-1;
    if (fabs(cos(a)) < 1e-12 || tan(a) < 0) return NAN;
    return sqrt(tan(a));
}

double Y(double x)
{
    if (x <= 0) return NAN;
    return 1.5*log(x);
}

void show(double x, double y)
{
    if (isfinite(y)) printf("%12g %14g\n", x, y);
    else printf("%12g      нет значения\n", x);
}

void table(TFun f, double a, double b, double h)
{
    puts("           x           f(x)");
    for (int i = 0; i <= (b-a)/h + 1e-10; i++) {
        double x = a+i*h;
        show(x, f(x));
    }
}

typedef struct {
    char name;
    double x, y;
} Point;

void put_point(Point p)
{
    printf("%c (%g, %g)\n",p.name,p.x,p.y);
}

int interval(TFun f, double a, double b)
{
    if (!isfinite(f(a)) || !isfinite(f(b))) return 0;
    if (f == S && a <= -1 && b >= -1) return 0;
    if (f == V && b > 1) {
        double start = a > 1 ? a*a-1 : 0;
        double end = b*b-1;
        double pi = acos(-1);
        double pole = (floor(start/pi)+0.5)*pi;
        if (end >= pole) return 0;
    }
    return 1;
}

void write_file(TFun f, double a, double b, double h)
{
    FILE *out = fopen("dat.txt","w");
    if (!out) {
        puts("Не удалось открыть dat.txt");
        return;
    }
    for (int i = 0; i <= (b-a)/h+1e-10; i++) {
        double y = f(a+i*h);
        if (i) fputc(',',out);
        if (isfinite(y)) fprintf(out,"%.15g",y);
        else fputs("nan",out);
    }
    fputc('\n',out);
    if (fclose(out)) puts("Ошибка записи");
    else puts("Значения записаны в dat.txt");
}

void read_file(TFun f)
{
    FILE *in = fopen("dat.txt","r");
    if (!in) {
        puts("Нет файла dat.txt");
        return;
    }
    double x;
    int n = 0;
    while (fscanf(in,"%lf",&x) == 1) {
        show(x,isfinite(x) ? f(x) : NAN);
        n++;
        int c = fgetc(in);
        if (c != ',' && c != EOF) ungetc(c,in);
    }
    if (!n || !feof(in)) puts("Проверьте числа в dat.txt");
    fclose(in);
}

void plot(TFun f, double a, double b)
{
    double y[60], min = 0, max = 0;
    char field[20][61];
    int count = 0;
    for (int i = 0; i < 60; i++) {
        y[i] = f(a+(b-a)*(i/59.0));
        if (!isfinite(y[i])) continue;
        if (!count || y[i] < min) min = y[i];
        if (!count || y[i] > max) max = y[i];
        count++;
    }
    if (!count) {
        puts("Нет точек для графика");
        return;
    }
    printf("x от %g до %g, y от %g до %g\n",a,b,min,max);
    if (min == max) {
        min -= 1;
        max += 1;
    }
    if (!(max > min) || !isfinite(max-min)) {
        puts("Слишком большой масштаб");
        return;
    }
    int x0 = -1, y0 = -1;
    if (a <= 0 && b >= 0) x0 = (int)round(-a/(b-a)*59);
    if (min <= 0 && max >= 0) y0 = (int)round(max/(max-min)*19);
    for (int j = 0; j < 20; j++) {
        for (int i = 0; i < 60; i++) {
            field[j][i] = ' ';
            if (i == x0) field[j][i] = '|';
            if (j == y0) field[j][i] = i == x0 ? '+' : '-';
        }
        field[j][60] = 0;
    }
    for (int i = 0; i < 60; i++) {
        if (!isfinite(y[i])) continue;
        int j = (int)round((max-y[i])/(max-min)*19);
        if (j >= 0 && j < 20) field[j][i] = '*';
    }
    for (int i = 0; i < 20; i++) puts(field[i]);
}

double golden(TFun f, double a, double b)
{
    double r = (sqrt(5)-1)/2;
    double best = f(a) > f(b) ? a : b;
    for (int i = 0; i < 150 && b-a > 1e-9; i++) {
        double c = b-r*(b-a);
        double d = a+r*(b-a);
        if (f(c) < f(d)) a = c;
        else b = d;
    }
    double x = a+(b-a)/2;
    if (f(x) > f(best)) best = x;
    return best;
}

void info(TFun f, double a, double b)
{
    int up = 0, down = 0, pos = 0, neg = 0, even = 1, odd = 1;
    double last = f(a);
    puts("Оценка по 1001 точке");
    for (int i = 0; i <= 1000; i++) {
        double step = (b-a)*(i/1000.0);
        double y = f(a+step), z = f(b-step);
        if (!isfinite(y) || !isfinite(z)) {
            puts("Есть точки вне области определения");
            return;
        }
        if (y > last) up = 1;
        if (y < last) down = 1;
        if (y > 0) pos = 1;
        if (y < 0) neg = 1;
        if (fabs(y-z) > 1e-8) even = 0;
        if (fabs(y+z) > 1e-8) odd = 0;
        last = y;
    }
    if (up && down) puts("Немонотонная");
    else if (up) puts("Возрастающая");
    else if (down) puts("Убывающая");
    else puts("Постоянная");
    puts(pos && neg ? "Меняет знак" : "Смена знака не обнаружена");
    if (even) puts("Симметрична относительно прямой x = (a+b)/2");
    else if (odd) puts("Симметрична относительно точки ((a+b)/2, 0)");
    else puts("Симметрия относительно середины интервала не обнаружена");
}

void points(TFun f, double a, double h, int n)
{
    Point p[1000];
    for (int i = 0; i < n; i++) {
        p[i].name = 'P';
        p[i].x = a+i*h;
        p[i].y = f(p[i].x);
    }
    for (int i = 0; i < n; i++) put_point(p[i]);
}

void matrix(TFun f, double a, double h, int n)
{
    double m[1000][2];
    for (int i = 0; i < n; i++) {
        m[i][0] = a+i*h;
        m[i][1] = f(m[i][0]);
    }
    puts("           x           f(x)");
    for (int i = 0; i < n; i++) show(m[i][0],m[i][1]);
}

void range(TFun f, double a, double b, double h, int n)
{
    double min = f(a), max = f(a);
    for (int i = 1; i <= n; i++) {
        double y = f(i == n ? b : a+i*h);
        if (y < min) min = y;
        if (y > max) max = y;
    }
    printf("Размах по x = %g, по y с заданным шагом = %g\n",b-a,max-min);
}

double *transform(TFun f, double xmin, double dx)
{
    static double a[20];
    for (int i = 0; i < 20; i++) a[i] = 2*f(xmin+i*dx);
    return a;
}

TFun choose(void)
{
    int k;
    printf("Функция: 1 - S, 2 - V, 3 - Y: ");
    if (scanf("%d",&k) != 1) return NULL;
    switch (k) {
    case 1: return S;
    case 2: return V;
    case 3: return Y;
    default: return NULL;
    }
}

int steps(double a, double b, double h)
{
    if (!isfinite(a) || !isfinite(b) || !isfinite(h) || h <= 0 || a > b) return 0;
    if ((b-a)/h >= 1000-1e-10) return 0;
    return (int)((b-a)/h+1e-10)+1;
}

void operations(TFun f)
{
    int k, n = 0;
    double a, b, h = 0;
    puts("1. Записать значения в dat.txt через запятую");
    puts("2. Вычислить функцию для аргументов из dat.txt");
    puts("3. Построить график");
    puts("4. Найти максимум методом золотого сечения");
    puts("5. Определить монотонность, знак и симметрию");
    puts("6. Сформировать массив точек");
    puts("7. Сформировать двумерный массив");
    puts("8. Найти размах по осям");
    printf("Операция: ");
    if (scanf("%d",&k) != 1 || k < 1 || k > 8) {
        puts("Неверная операция");
        return;
    }
    if (k == 2) {
        read_file(f);
        return;
    }
    printf("Начало и конец интервала: ");
    if (scanf("%lf%lf",&a,&b) != 2 || !(a < b) || !isfinite(b-a)) {
        puts("Неверный интервал");
        return;
    }
    if (k != 3 && !interval(f,a,b)) {
        puts("Интервал содержит точки вне области определения");
        return;
    }
    if (k == 1 || k >= 6) {
        printf("Шаг: ");
        if (scanf("%lf",&h) != 1 || !(n = steps(a,b,h))) {
            puts("Нужен положительный шаг и не более 1000 точек");
            return;
        }
    }
    switch (k) {
    case 1: write_file(f,a,b,h); break;
    case 3: plot(f,a,b); break;
    case 4: {
        double x = golden(f,a,b);
        puts("Оценка для интервала с одним максимумом");
        printf("x = %.10g, максимум = %.10g\n",x,f(x));
        break;
    }
    case 5: info(f,a,b); break;
    case 6: points(f,a,h,n); break;
    case 7: matrix(f,a,h,n); break;
    case 8: range(f,a,b,h,n); break;
    }
}

int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int k;
    double a, b, h;
    while (1) {
        puts("\n1. Вычислить значение");
        puts("2. Табулировать");
        puts("3. Выполнить операцию");
        puts("4. Вариант 23. Получить 20 удвоенных значений");
        puts("0. Выход");
        printf("Пункт: ");
        if (scanf("%d",&k) != 1 || !k) return 0;
        if (k < 1 || k > 4) {
            puts("Неверный пункт");
            continue;
        }
        TFun f = choose();
        if (!f) {
            puts("Неверная функция");
            continue;
        }
        switch (k) {
        case 1:
            printf("x: ");
            if (scanf("%lf",&a) != 1) return 1;
            show(a,isfinite(a) ? f(a) : NAN);
            break;
        case 2:
            printf("Начало, конец и шаг: ");
            if (scanf("%lf%lf%lf",&a,&b,&h) != 3) return 1;
            if (steps(a,b,h)) table(f,a,b,h);
            else puts("Проверьте границы и шаг. Допускается до 1000 точек");
            break;
        case 3:
            operations(f);
            break;
        case 4: {
            printf("Начало и шаг: ");
            if (scanf("%lf%lf",&a,&h) != 2) return 1;
            if (h == 0 || !isfinite(a+19*h)) {
                puts("Проверьте начало и шаг");
                break;
            }
            double *v = transform(f,a,h);
            puts("           x         2*f(x)");
            for (int i = 0; i < 20; i++) show(a+i*h,v[i]);
            break;
        }
        }
    }
}
