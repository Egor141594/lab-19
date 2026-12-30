#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define NOMINMAX
#include <windows.h>
#include <math.h>

typedef struct {
    char last[50], name[50], middle[50], job[80], sex[20];
    int d, m, y;
} Employee;

int days(int m, int y)
{
    int a[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (m < 1 || m > 12) return 0;
    if (m == 2 && y%4 == 0 && (y%100 != 0 || y%400 == 0)) return 29;
    return a[m-1];
}

int read(Employee *a, int n)
{
    puts("Фамилия имя отчество должность пол дд.мм.гггг (вместо пробелов внутри поля вводите _)");
    for (int i = 0; i < n; i++) {
        printf("%d: ", i+1);
        if (scanf("%49s%49s%49s%79s%19s%d.%d.%d", a[i].last, a[i].name,
            a[i].middle, a[i].job, a[i].sex, &a[i].d, &a[i].m, &a[i].y) != 8) return 0;
        if (a[i].m < 1 || a[i].m > 12 || a[i].d < 1 || a[i].y < 1 ||
            a[i].d > days(a[i].m,a[i].y)) {
            puts("Неверная дата");
            return 0;
        }
    }
    return 1;
}

void print(FILE *f, Employee a)
{
    fprintf(f, "%s %s %s %s %s %02d.%02d.%04d\n", a.last, a.name, a.middle,
        a.job, a.sex, a.d, a.m, a.y);
}

double value(double x)
{
    return x*x - pow(cos(x+1), 2);
}

int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    Employee staff[10];
    double a, b, h;
    int mode, n;
    FILE *f = fopen("number.txt","a+");
    if (!f) return 1;
    rewind(f);
    int empty = fgetc(f) == EOF;
    fseek(f, 0, SEEK_END);
    if (empty) fprintf(f,"7\n");
    else fprintf(f,"12.56\n");
    fclose(f);

    printf("В number.txt добавлено %s\n",empty ? "7" : "12.56");
    puts("Таблица x и y = x^2 - cos^2(x+1) для temp.txt");
    printf("1 - создать таблицу, 2 - дописать: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) return 1;
    printf("Начало, конец и шаг: ");
    if (scanf("%lf%lf%lf", &a, &b, &h) != 3 || !isfinite(a) || !isfinite(b) ||
        !isfinite(h) || h == 0 || (b-a)/h < 0 || (b-a)/h > 1000000) {
        puts("Проверьте границы и шаг");
        return 1;
    }
    f = fopen("temp.txt", mode == 1 ? "w" : "a");
    if (!f) return 1;
    for (int i = 0; i <= (b-a)/h + 1e-10; i++) {
        double x = a+i*h;
        fprintf(f, "%.15g %.15g\n", x, value(x));
    }
    fclose(f);
    printf("Вариант 23. Количество сотрудников (5-10): ");
    if (scanf("%d", &n) != 1 || n < 5 || n > 10 || !read(staff,n)) return 1;
    printf("Сотрудники: 1 - новый файл, 2 - дописать: ");
    if (scanf("%d",&mode) != 1 || (mode != 1 && mode != 2)) return 1;
    f = fopen("staff.txt", mode == 1 ? "w" : "a");
    if (!f) return 1;
    for (int i = 0; i < n; i++) print(f, staff[i]);
    fclose(f);
    puts("Записаны number.txt, temp.txt и staff.txt");
    return 0;
}
