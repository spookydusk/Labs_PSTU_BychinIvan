#include <iostream>
#include <cmath>
#include <clocale>

using namespace std;

double f(double x)
{
    return 3.0 * sin(sqrt(x)) + 0.35 * x - 3.8;
}

double df(double x)
{
    return (3.0 * cos(sqrt(x))) / (2.0 * sqrt(x)) + 0.35;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    double x0 = 2.0;        // начальное приближение
    double x1 = x0 - (f(x0) / df(x0));
    double eps = 0.000001;
    int iter = 1;

    while (fabs(x1 - x0) > eps)
    {
        x0 = x1;
        x1 = x0 - (f(x0) / df(x0));
        iter++;
    }
    cout << "Найденный корень: " << x1 << endl;
    cout << "Точное значение:  2.2985" << endl;
    cout << "Количество итераций: " << iter << endl;

    return 0;
}