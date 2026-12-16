#include <iostream>
#include <clocale>
#include <windows.h>
#include <cstdarg>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <vector>

using namespace std;

// ЗАДАНИЕ 1: СТРУКТУРА И УМАЛЧИВАЕМЫЕ ПАРАМЕТРЫ
struct Student {
    char surname[50];
    char name[50];
    double rating;
};

void print_student(const char* surname = "Аптуков", const char* name = "Вадим", double rating = 95.5) {
    Student st;
    strcpy_s(st.surname, surname);
    strcpy_s(st.name, name);
    st.rating = rating;
    cout << "Фамилия: " << st.surname << " | Имя: " << st.name << " | Рейтинг: " << st.rating << "\n";
}

// ЗАДАНИЕ 2: ПЕРЕМЕННОЕ ЧИСЛО ПАРАМЕТРОВ
double average_params(int count, ...) {
    if (count <= 0) return 0.0;
    va_list args;
    va_start(args, count);
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += va_arg(args, double);
    }
    va_end(args);
    return sum / count;
}

// ЗАДАНИЕ 3: ПЕРЕГРУЖЕННЫЕ ФУНКЦИИ
int find_min(const int* arr, int n) {
    int min_val = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min_val) min_val = arr[i];
    }
    return min_val;
}

double find_min(const double* arr, int n) {
    double min_val = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min_val) min_val = arr[i];
    }
    return min_val;
}

char find_min(const char* arr, int n) {
    char min_val = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min_val) min_val = arr[i];
    }
    return min_val;
}

// ЗАДАНИЕ 4: ШАБЛОН ФУНКЦИИ
template <typename T>
T find_min_tpl(const T* arr, int n) {
    T min_val = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min_val) min_val = arr[i];
    }
    return min_val;
}

// ЗАДАНИЕ 5: ФУНКЦИИ УРАВНЕНИЯ И ТРИ МЕТОДА РЕШЕНИЯ
double f_eq(double x) {
    return 0.25 * x * x * x + x - 1.2502;
}

double df_eq(double x) {
    return 0.75 * x * x + 1.0;
}

double phi_eq(double x) {
    return 1.2502 - 0.25 * x * x * x;
}

// 5.1. Метод итераций (с выводом каждого шага)
double solve_iteration(double (*func)(double), double x0, double eps, int& iter_count) {
    cout << "\n  Ход метода итераций:\n";
    double x_prev = x0;
    double x_curr = func(x_prev);
    iter_count = 1;
    cout << "  Итерация " << iter_count << ": x = " << x_curr << "\n";

    while (fabs(x_curr - x_prev) >= eps) {
        x_prev = x_curr;
        x_curr = func(x_prev);
        iter_count++;
        cout << "  Итерация " << iter_count << ": x = " << x_curr << "\n";
    }
    return x_curr;
}

// 5.2. Метод половинного деления (с выводом каждого шага)
double solve_bisection(double (*func)(double), double a, double b, double eps, int& iter_count) {
    cout << "\n  Ход метода половинного деления:\n";
    iter_count = 0;
    double c = a;
    while ((b - a) >= eps) {
        c = (a + b) / 2.0;
        iter_count++;
        cout << "  Итерация " << iter_count << ": x (середина c) = " << c << " [отрезок: " << a << "; " << b << "]\n";
        if (fabs(func(c)) < 1e-12) break;
        if (func(a) * func(c) < 0) b = c;
        else a = c;
    }
    return (a + b) / 2.0;
}

// 5.3. Метод Ньютона (с выводом каждого шага)
double solve_newton(double (*func)(double), double (*dfunc)(double), double x0, double eps, int& iter_count) {
    cout << "\n  Ход метода Ньютона:\n";
    double x_prev = x0;
    double x_curr = x_prev - func(x_prev) / dfunc(x_prev);
    iter_count = 1;
    cout << "  Итерация " << iter_count << ": x = " << x_curr << "\n";

    while (fabs(x_curr - x_prev) >= eps) {
        x_prev = x_curr;
        x_curr = x_prev - func(x_prev) / dfunc(x_prev);
        iter_count++;
        cout << "  Итерация " << iter_count << ": x = " << x_curr << "\n";
    }
    return x_curr;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    // ЗАДАНИЕ 1
    cout << "1. ФУНКЦИЯ С УМАЛЧИВАЕМЫМИ ПАРАМЕТРАМИ\n";
    char s_in[50], n_in[50];
    double r_in;

    cout << "Введите фамилию, имя и рейтинг (через пробел) для вызова с 3 параметрами: ";
    cin >> s_in >> n_in >> r_in;
    cout << "а) Все параметры заданы явно: ";
    print_student(s_in, n_in, r_in);

    cout << "б) Все параметры опущены: ";
    print_student();

    cout << "Введите фамилию и имя (через пробел) для вызова с 2 параметрами: ";
    cin >> s_in >> n_in;
    cout << "в) Опущен 1 параметр с конца: ";
    print_student(s_in, n_in);

    cout << "Введите фамилию для вызова с 1 параметром: ";
    cin >> s_in;
    cout << "г) Опущены 2 параметра с конца: ";
    print_student(s_in);

    // ЗАДАНИЕ 2
    cout << "\n2. ФУНКЦИЯ С ПЕРЕМЕННЫМ ЧИСЛОМ ПАРАМЕТРОВ\n";
    double v[6];
    cout << "Введите 3 числа (через пробел): ";
    cin >> v[0] >> v[1] >> v[2];
    cout << "Среднее для 3 чисел: " << average_params(3, v[0], v[1], v[2]) << "\n";

    cout << "Введите 5 чисел (через пробел): ";
    for (int i = 0; i < 5; i++) cin >> v[i];
    cout << "Среднее для 5 чисел: " << average_params(5, v[0], v[1], v[2], v[3], v[4]) << "\n";

    cout << "Введите 6 чисел (через пробел): ";
    for (int i = 0; i < 6; i++) cin >> v[i];
    cout << "Среднее для 6 чисел: " << average_params(6, v[0], v[1], v[2], v[3], v[4], v[5]) << "\n";

    // ЗАДАНИЕ 3 и 4
    cout << "\n3 И 4. ПЕРЕГРУЖЕННЫЕ ФУНКЦИИ И ШАБЛОН (МИНИМУМ МАССИВА)\n";
    int n_int, n_dbl, n_chr;

    cout << "Введите размер массива int: ";
    cin >> n_int;
    vector<int> arr_int(n_int);
    cout << "Введите " << n_int << " целых чисел: ";
    for (int i = 0; i < n_int; i++) cin >> arr_int[i];

    cout << "Введите размер массива double: ";
    cin >> n_dbl;
    vector<double> arr_dbl(n_dbl);
    cout << "Введите " << n_dbl << " дробных чисел: ";
    for (int i = 0; i < n_dbl; i++) cin >> arr_dbl[i];

    cout << "Введите размер массива char: ";
    cin >> n_chr;
    vector<char> arr_chr(n_chr);
    cout << "Введите " << n_chr << " символов (через пробел): ";
    for (int i = 0; i < n_chr; i++) cin >> arr_chr[i];

    cout << "\nРезультаты перегруженных функций:\n";
    cout << "Минимум int: " << find_min(arr_int.data(), n_int) << "\n";
    cout << "Минимум double: " << find_min(arr_dbl.data(), n_dbl) << "\n";
    cout << "Минимум char: " << find_min(arr_chr.data(), n_chr) << "\n";

    cout << "\nРезультаты шаблона функции:\n";
    cout << "Шаблон минимум int: " << find_min_tpl(arr_int.data(), n_int) << "\n";
    cout << "Шаблон минимум double: " << find_min_tpl(arr_dbl.data(), n_dbl) << "\n";
    cout << "Шаблон минимум char: " << find_min_tpl(arr_chr.data(), n_chr) << "\n";

    // ЗАДАНИЕ 5
    cout << "\n5. РЕШЕНИЕ УРАВНЕНИЯ 0.25 * x^3 + x - 1.2502 = 0\n";
    double eps, exact_root, x0_it, a_bis, b_bis, x0_newt;

    cout << "Введите точность eps (например, 0.0001): ";
    cin >> eps;
    cout << "Введите эталонное (точное) значение корня (например, 1.0001): ";
    cin >> exact_root;
    cout << "Введите начальное приближение x0 для метода итераций (например, 0.5): ";
    cin >> x0_it;
    cout << "Введите границы отрезка [a; b] через пробел для метода половинного деления (например, 0 2): ";
    cin >> a_bis >> b_bis;
    cout << "Введите начальное приближение x0 для метода Ньютона (например, 2.0): ";
    cin >> x0_newt;

    cout << fixed << setprecision(5);

    int iter_it = 0, iter_bis = 0, iter_newt = 0;
    double root_it = solve_iteration(phi_eq, x0_it, eps, iter_it);
    double root_bis = solve_bisection(f_eq, a_bis, b_bis, eps, iter_bis);
    double root_newt = solve_newton(f_eq, df_eq, x0_newt, eps, iter_newt);

    cout << "\nИТОГОВЫЕ РЕЗУЛЬТАТЫ:\n";
    cout << "Точное значение корня: " << exact_root << " (точность eps = " << eps << ")\n\n";

    cout << "5.1. Метод итераций (x0 = " << x0_it << "):\n";
    cout << "  Найденный корень: " << root_it << " | Итераций: " << iter_it << " | Погрешность: " << fabs(root_it - exact_root) << "\n";

    cout << "5.2. Метод половинного деления ([" << a_bis << "; " << b_bis << "]):\n";
    cout << "  Найденный корень: " << root_bis << " | Итераций: " << iter_bis << " | Погрешность: " << fabs(root_bis - exact_root) << "\n";

    cout << "5.3. Метод Ньютона (x0 = " << x0_newt << "):\n";
    cout << "  Найденный корень: " << root_newt << " | Итераций: " << iter_newt << " | Погрешность: " << fabs(root_newt - exact_root) << "\n";

    return 0;
}

/*

Смирнов Алексей 88.4
Иванов Иван
Петров
10.0 20.0 30.0
2.5 4.5 6.0 8.0 9.0
1.0 2.0 3.0 4.0 5.0 6.0
5 14 -5 28 0 9
4 4.2 1.15 -3.7 8.9
5 д б я а к
0.0001
1.0001
0.5
0 2
2.0

*/
