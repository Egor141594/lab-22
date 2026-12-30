#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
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
    else printf("%12g      undefined\n", x);
}

void table(TFun f, double a, double b, double h)
{
    puts("           x           f(x)");
    for (int i = 0; i <= (b-a)/h + 1e-10; i++) {
        double x = a+i*h;
        show(x, f(x));
    }
}

void info(TFun f, double a, double b)
{
    int up = 0, down = 0, pos = 0, neg = 0, even = 1, odd = 1;
    double last = f(a);
    if ((f == S && a <= -1 && b >= -1) || (f == Y && a <= 0) ||
        (f == V && b > 1 && (b*b - pow(fmax(a,1),2) >= acos(-1)/2 ||
        floor((b*b-1)/acos(-1)) != floor((pow(fmax(a,1),2)-1)/acos(-1))))) {
        puts("Interval contains undefined points");
        return;
    }
    puts("Estimate from 1001 points:");
    for (int i = 0; i <= 1000; i++) {
        double x = a+(b-a)*i/1000;
        double y = f(x), z = f(b-(b-a)*i/1000);
        if (!isfinite(y) || !isfinite(z)) {
            puts("Interval contains undefined points");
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
    if (up && down) puts("Not monotone");
    else if (up) puts("Increasing");
    else if (down) puts("Decreasing");
    else puts("Constant");
    puts(pos && neg ? "Changes sign" : "No sign change");
    if (even) puts("Symmetric about the middle vertical line");
    else if (odd) puts("Symmetric about ((a+b)/2, 0)");
    else puts("No symmetry");
}

double *transform(TFun f, double xmin, double dx)
{
    static double a[20];
    for (int i = 0; i < 20; i++) a[i] = 2*f(xmin+i*dx);
    return a;
}

int main(void)
{
    int k, n;
    double a, b, h, *v;
    TFun f;
    while (1) {
        puts("1 Value  2 Table  3 Properties  4 Double 20 values  0 Exit");
        if (scanf("%d",&k) != 1 || k == 0) return 0;
        if (k < 1 || k > 4) continue;
        puts("1 S  2 V  3 Y");
        if (scanf("%d",&n) != 1) return 1;
        switch (n) {
        case 1: f = S; break;
        case 2: f = V; break;
        case 3: f = Y; break;
        default: continue;
        }
        switch (k) {
        case 1:
            printf("x: ");
            if (scanf("%lf",&a) != 1) return 1;
            show(a,f(a));
            break;
        case 2:
            printf("Start, end, step: ");
            if (scanf("%lf%lf%lf",&a,&b,&h) != 3) return 1;
            if (h > 0 && b >= a && (b-a)/h <= 100000) table(f,a,b,h);
            else puts("Invalid interval or step");
            break;
        case 3:
            printf("Start, end: ");
            if (scanf("%lf%lf",&a,&b) != 2) return 1;
            if (a < b) info(f,a,b);
            else puts("Invalid interval");
            break;
        case 4:
            printf("Start, step: ");
            if (scanf("%lf%lf",&a,&h) != 2) return 1;
            if (h == 0) {
                puts("Zero step");
                break;
            }
            v = transform(f,a,h);
            for (int i = 0; i < 20; i++) show(a+i*h,v[i]);
        }
    }
}
