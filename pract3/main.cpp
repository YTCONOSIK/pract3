#include <iostream>
#include <cmath>
#include <iomanip>
#include <fcntl.h>
#include <io.h>
#include <Windows.h>
using namespace std;
//meow
double t[4] = { 0, 1, 2, 3 };
double v[4] = { 10, 25, 22, -5 };
double DD[4][4];


void buildTable() {

    for (int i = 0; i < 4; i++) {
        DD[i][0] = v[i];
    }


    for (int j = 1; j < 4; j++) {
        for (int i = 0; i < 4 - j; i++) {
            DD[i][j] = (DD[i + 1][j - 1] - DD[i][j - 1]) / (t[i + j] - t[i]);
        }
    }
}


double newton(double x) {
    double res = DD[0][0];
    double prod = 1.0;

    for (int j = 1; j < 4; j++) {
        prod = prod * (x - t[j - 1]);
        res = res + DD[0][j] * prod;
    }

    return res;
}


double bisect(double a, double b, double eps) {
    int iter = 0;

    while ((b - a) / 2.0 > eps) {
        double m = (a + b) / 2.0;
        double fm = newton(m);


        if (newton(a) * fm < 0) {
            b = m;
        }
        else {
            a = m;
        }

        iter++;
        cout << "Итерация " << iter << ": m = " << fixed << setprecision(4)
            << m << ", f(m) = " << fm << endl;
    }

    return (a + b) / 2.0;
}

double simp(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = newton(a) + newton(b);

    //промеж точки
    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        if (i % 2 == 1) {
            sum = sum + 4.0 * newton(x);
        }
        else {
            sum = sum + 2.0 * newton(x);
        }
    }

    return sum * h / 3.0;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    buildTable();

    //1.
    cout << "1\n";
    cout << fixed << setprecision(4);
    cout << "Коэффициенты: ";
    for (int j = 0; j < 4; j++) {
        cout << DD[0][j] << " ";
    }
    cout << "\n";

    cout << "v(1.5) = " << newton(1.5) << " мс\n\n" ;

    //2.
    cout << "2\n";
    double a = 2.5, b = 3.0;
    cout << "[" << a << "; " << b << "]\n";

    double root = bisect(a, b, 0.01);
    cout << "t = " << root << " с\n\n";

    //3.
    cout << "3.\n" ;

    double S2 = simp(0, 2, 2);
    cout << "S(n=2) = " << S2 << " м\n";

    double S4 = simp(0, 2, 4);
    cout << "S(n=4) = " << S4 << " м\n";
    // fabs - модуль

    double err = fabs(S4 - S2) / 15.0;
    cout << "Погрешность: " << err << " м\n";
    system("pause");
    return 0;
}