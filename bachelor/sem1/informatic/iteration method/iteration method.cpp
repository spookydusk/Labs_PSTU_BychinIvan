#include <iostream>
#include <cmath>
#include <clocale>
#include <iomanip>
using namespace std;

double f(double x)
{
	return 3 * sin(sqrt(x)) + 0.35 * x - 3.8;
}

double fi(double x)
{
	return (3.8 - 3 * sin(sqrt(x))) / 0.35;
}

double dfi(double x)
{
	return -(3 * cos(sqrt(x))) / (0.7 * sqrt(x));
}

int main()
{
	setlocale(LC_ALL, "Russian");
	double a = 2, b = 3, eps = 0.000001;
	double x0 = (a + b) / 2;
	if (fabs(dfi(x0)) >= 1)
	{
		cout << "Условие сходимости не выполнено!" << endl;
		return 1;
	}
	double x1 = fi(x0);
	int iter = 1;
	while (fabs(x1 - x0) > eps)
	{
		x0 = x1;
		x1 = fi(x0);
		iter++;
	}
	cout << fixed << setprecision(4);
	cout << "Найденный корень: " << x1 << endl;
	cout << "Точное значение:  2.2985" << endl;
	cout << "Количество итераций: " << iter << endl;

	return 0;
}