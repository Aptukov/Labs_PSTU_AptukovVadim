#include <iostream>
#include <clocale>
#include <windows.h>
#include <cstdarg>
#include <cmath>
#include <cstring>
#include <iomanip>

using namespace std;

//  ЗАДАНИЕ 1: СТРУКТУРА И УМАЛЧИВАЕМЫЕ ПАРАМЕТРЫ 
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

    cout << "Фамилия: " << st.surname
         << " | Имя: " << st.name
         << " | Рейтинг: " << st.rating << "\n";
}

//  ЗАДАНИЕ 2: ПЕРЕМЕННОЕ ЧИСЛО ПАРАМЕТРОВ 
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

//  ЗАДАНИЕ 3: ПЕРЕГРУЖЕННЫЕ ФУНКЦИИ 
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

//  ЗАДАНИЕ 4: ШАБЛОН ФУНКЦИИ 
template <typename T>
T find_min_tpl(const T* arr, int n) {
    T min_val = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < min_val) min_val = arr[i];
    }
    return min_val;
}

//  ЗАДАНИЕ 5: ФУНКЦИИ УРАВНЕНИЯ И ТРИ МЕТОДА РЕШЕНИЯ 
// Исходное уравнение: f(x) = 0.25 * x^3 + x - 1.2502 = 0
double f_eq(double x) {
    return 0.25 * x * x * x + x - 1.2502;
}

// Производная для метода Ньютона: f'(x) = 0.75 * x^2 + 1
double df_eq(double x) {
    return 0.75 * x * x + 1.0;
}

// Каноническая форма для метода итераций: x = phi(x) = 1.2502 - 0.25 * x^3
double phi_eq(double x) {
    return 1.2502 - 0.25 * x * x * x;
}

// 5.1. Метод итераций
double solve_iteration(double (*func)(double), double x0, double eps, int& iter_count) {
    double x_prev = x0;
    double x_curr = func(x_prev);
    iter_count = 1;

    while (fabs(x_curr - x_prev) >= eps) {
        x_prev = x_curr;
        x_curr = func(x_prev);
        iter_count++;
    }
    return x_curr;
}

// 5.2. Метод половинного деления
double solve_bisection(double (*func)(double), double a, double b, double eps, int& iter_count) {
    iter_count = 0;
    double c = a;
    while ((b - a) >= eps) {
        c = (a + b) / 2.0;
        iter_count++;
        if (fabs(func(c)) < 1e-12) break;
        if (func(a) * func(c) < 0) b = c;
        else a = c;
    }
    return (a + b) / 2.0;
}

// 5.3. Метод Ньютона (касательных)
double solve_newton(double (*func)(double), double (*dfunc)(double), double x0, double eps, int& iter_count) {
    double x_prev = x0;
    double x_curr = x_prev - func(x_prev) / dfunc(x_prev);
    iter_count = 1;

    while (fabs(x_curr - x_prev) >= eps) {
        x_prev = x_curr;
        x_curr = x_prev - func(x_prev) / dfunc(x_prev);
        iter_count++;
    }
    return x_curr;
}

int main() {
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    cout << "1. ФУНКЦИЯ С УМАЛЧИВАЕМЫМИ ПАРАМЕТРАМИ\n";
    cout << "а) Все параметры заданы явно:      ";
    print_student("Смирнов", "Алексей", 88.4);

    cout << "б) Все параметры опущены:          ";
    print_student();

    cout << "в) Опущен 1 параметр с конца:      ";
    print_student("Иванов", "Иван");

    cout << "г) Опущены 2 параметра с конца:    ";
    print_student("Петров");

    cout << "\n2. ФУНКЦИЯ С ПЕРЕМЕННЫМ ЧИСЛОМ ПАРАМЕТРОВ\n";
    cout << "Среднее для 3 чисел (10.0, 20.0, 30.0):             " << average_params(3, 10.0, 20.0, 30.0) << "\n";
    cout << "Среднее для 5 чисел (2.5, 4.5, 6.0, 8.0, 9.0):      " << average_params(5, 2.5, 4.5, 6.0, 8.0, 9.0) << "\n";
    cout << "Среднее для 6 чисел (1.0, 2.0, 3.0, 4.0, 5.0, 6.0): " << average_params(6, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0) << "\n";

    cout << "\n3. ПЕРЕГРУЖЕННЫЕ ФУНКЦИИ (МИНИМУМ МАССИВА)\n";
    int arr_int[] = { 14, -5, 28, 0, 9 };
    double arr_dbl[] = { 4.2, 1.15, -3.7, 8.9 };
    char arr_chr[] = { 'д', 'б', 'я', 'а', 'к' };

    cout << "Минимум int:    " << find_min(arr_int, 5) << "\n";
    cout << "Минимум double: " << find_min(arr_dbl, 4) << "\n";
    cout << "Минимум char:   " << find_min(arr_chr, 5) << "\n";

    cout << "\n4. ШАБЛОН ФУНКЦИИ (МИНИМУМ МАССИВА)\n";
    cout << "Шаблон минимум int:    " << find_min_tpl(arr_int, 5) << "\n";
    cout << "Шаблон минимум double: " << find_min_tpl(arr_dbl, 4) << "\n";
    cout << "Шаблон минимум char:   " << find_min_tpl(arr_chr, 5) << "\n";

    cout << "\n5. РЕШЕНИЕ УРАВНЕНИЯ 0.25 * x^3 + x - 1.2502 = 0 НА [0; 2]\n";
    double eps = 0.0001;
    double exact_root = 1.0001;
    int iter_it = 0, iter_bis = 0, iter_newt = 0;

    double root_it   = solve_iteration(phi_eq, 0.5, eps, iter_it);
    double root_bis  = solve_bisection(f_eq, 0.0, 2.0, eps, iter_bis);
    double root_newt = solve_newton(f_eq, df_eq, 2.0, eps, iter_newt);

    cout << fixed << setprecision(5);
    cout << "Точное значение корня: " << exact_root << " (точность eps = " << eps << ")\n\n";

    cout << "5.1. Метод итераций (x0 = 0.5):\n";
    cout << "     Найденный корень: " << root_it << " | Итераций: " << iter_it
         << " | Погрешность: " << fabs(root_it - exact_root) << "\n";

    cout << "5.2. Метод половинного деления ([0; 2]):\n";
    cout << "     Найденный корень: " << root_bis << " | Итераций: " << iter_bis
         << " | Погрешность: " << fabs(root_bis - exact_root) << "\n";

    cout << "5.3. Метод Ньютона (x0 = 2.0):\n";
    cout << "     Найденный корень: " << root_newt << " | Итераций: " << iter_newt
         << " | Погрешность: " << fabs(root_newt - exact_root) << "\n";

    return 0;
}
