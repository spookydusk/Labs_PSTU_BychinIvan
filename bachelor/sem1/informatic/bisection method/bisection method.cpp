#include <iostream>
#include <cmath>
#include <clocale>
#include <iomanip>
using namespace std;

double f(double x)
{
    return 3 * sin(sqrt(x)) + 0.35 * x - 3.8;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    double a = 2, b = 3, eps = 0.000001;
    if (f(a) * f(b) >= 0)
    {
        cout << "На заданном отрезке корней нет или их четное количество." << endl;
        return 1;
    }
    double x0 = (a + b) / 2;
    int iter = 0;
    while (fabs(a - x0) > eps && fabs(b - x0) > eps && f(x0) != 0)
    {
        if (f(a) * f(x0) < 0)
        {
            b = x0;
        }
        else if (f(b) * f(x0) < 0)
        {
            a = x0;
        }
        x0 = (a + b) / 2;
        iter++;
    }
    cout << fixed << setprecision(4);
    cout << "Найденный корень: " << x0 << endl;
    cout << "Точное значение:  2.2985" << endl;
    cout << "Количество итераций: " << iter << endl;
    return 0;
}