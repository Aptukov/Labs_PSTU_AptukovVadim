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
    int course;
    char group[20];
};

void print_student(const char* surname = "Аптуков", int course = 1, const char* group = "РИС-26-1б") {
    Student st;
    strcpy_s(st.surname, surname);
    st.course = course;
    strcpy_s(st.group, group);

    cout << "Фамилия: " << st.surname
         << " | Курс: " << st.course
         << " | Группа: " << st.group << "\n";
}

//  ЗАДАНИЕ 2: ПЕРЕМЕННОЕ ЧИСЛО ПАРАМЕТРОВ 
int max_even_pos(int count, ...) {
    if (count < 2) {
        cout << "Недостаточно параметров для выбора четных позиций.\n";
        return 0;
    }
    va_list args;
    va_start(args, count);

    int max_val = 0;
    bool first_even = true;

    for (int i = 1; i <= count; i++) {
        int val = va_arg(args, int);
        if (i % 2 == 0) {
            if (first_even || val > max_val) {
                max_val = val;
                first_even = false;
            }
        }
    }
    va_end(args);
    return max_val;
}

//  ЗАДАНИЕ 3: ПЕРЕГРУЖЕННЫЕ ФУНКЦИИ 
void remove_by_key(int*& arr, int& n, int key) {
    int new_n = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] != key) new_n++;
    }
    int* tmp = new int[new_n];
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] != key) tmp[j++] = arr[i];
    }
    delete[] arr;
    arr = tmp;
    n = new_n;
}

void remove_by_key(double*& arr, int& n, double key) {
    int new_n = 0;
    for (int i = 0; i < n; i++) {
        if (fabs(arr[i] - key) > 1e-9) new_n++;
    }
    double* tmp = new double[new_n];
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (fabs(arr[i] - key) > 1e-9) tmp[j++] = arr[i];
    }
    delete[] arr;
    arr = tmp;
    n = new_n;
}

void remove_by_key(char*& arr, int& n, char key) {
    int new_n = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] != key) new_n++;
    }
    char* tmp = new char[new_n];
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] != key) tmp[j++] = arr[i];
    }
    delete[] arr;
    arr = tmp;
    n = new_n;
}

//  ЗАДАНИЕ 4: ШАБЛОН ФУНКЦИИ 
template <typename T>
void remove_by_key_tpl(T*& arr, int& n, T key) {
    int new_n = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] != key) new_n++;
    }
    T* tmp = new T[new_n];
    int j = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] != key) tmp[j++] = arr[i];
    }
    delete[] arr;
    arr = tmp;
    n = new_n;
}

template <typename T>
void print_array(const T* arr, int n, const char* label) {
    cout << label << ": ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << "\n";
}

//  ЗАДАНИЕ 5: МЕТОД ИТЕРАЦИЙ И УКАЗАТЕЛЬ НА ФУНКЦИЮ 
// Исходное уравнение: x - 2 + sin(1/x) = 0  =>  x = 2 - sin(1/x)
double phi(double x) {
    return 2.0 - sin(1.0 / x);
}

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

int main() {
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    cout << "1. ФУНКЦИЯ С УМАЛЧИВАЕМЫМИ ПАРАМЕТРАМИ\n";
    cout << "а) Все параметры заданы явно:      ";
    print_student("Смирнов", 2, "ИВТ-25-2б");

    cout << "б) Все параметры опущены:          ";
    print_student();

    cout << "в) Опущен 1 параметр с конца:      ";
    print_student("Полякова", 3);

    cout << "г) Опущены 2 параметра с конца:    ";
    print_student("Петров");

    cout << "\n2. ФУНКЦИЯ С ПЕРЕМЕННЫМ ЧИСЛОМ ПАРАМЕТРОВ\n";
    cout << "Вызов 1 (4 числа: 10, 25, 40, 18) -> макс. на четных местах (25, 18): "
         << max_even_pos(4, 10, 25, 40, 18) << "\n";
    cout << "Вызов 2 (6 чисел: 5, 12, 99, 44, 7, 31) -> макс. на четных местах (12, 44, 31): "
         << max_even_pos(6, 5, 12, 99, 44, 7, 31) << "\n";
    cout << "Вызов 3 (7 чисел: 100, -5, 200, -2, 300, -10, 400) -> макс. на четных местах (-5, -2, -10): "
         << max_even_pos(7, 100, -5, 200, -2, 300, -10, 400) << "\n";

    cout << "\n3. ПЕРЕГРУЖЕННЫЕ ФУНКЦИИ (УДАЛЕНИЕ ПО КЛЮЧУ)\n";
    int n_int = 6;
    int* arr_int = new int[n_int]{ 10, 20, 30, 20, 40, 50 };
    print_array(arr_int, n_int, "int до удаления (ключ 20)");
    remove_by_key(arr_int, n_int, 20);
    print_array(arr_int, n_int, "int после удаления");
    delete[] arr_int;

    int n_dbl = 5;
    double* arr_dbl = new double[n_dbl]{ 1.5, 2.7, 3.1, 2.7, 4.9 };
    print_array(arr_dbl, n_dbl, "double до удаления (ключ 2.7)");
    remove_by_key(arr_dbl, n_dbl, 2.7);
    print_array(arr_dbl, n_dbl, "double после удаления");
    delete[] arr_dbl;

    int n_chr = 7;
    char* arr_chr = new char[n_chr]{ 'п', 'р', 'о', 'г', 'р', 'а', 'м' };
    print_array(arr_chr, n_chr, "char до удаления (ключ 'р')");
    remove_by_key(arr_chr, n_chr, 'р');
    print_array(arr_chr, n_chr, "char после удаления");
    delete[] arr_chr;

    cout << "\n4. ШАБЛОН ФУНКЦИИ (УДАЛЕНИЕ ПО КЛЮЧУ)\n";
    int tn_int = 5;
    int* tarr_int = new int[tn_int]{ 5, 8, 5, 12, 9 };
    print_array(tarr_int, tn_int, "Шаблон int до удаления (ключ 5)");
    remove_by_key_tpl(tarr_int, tn_int, 5);
    print_array(tarr_int, tn_int, "Шаблон int после удаления");
    delete[] tarr_int;

    int tn_dbl = 4;
    double* tarr_dbl = new double[tn_dbl]{ 0.5, 9.2, 4.4, 9.2 };
    print_array(tarr_dbl, tn_dbl, "Шаблон double до удаления (ключ 9.2)");
    remove_by_key_tpl(tarr_dbl, tn_dbl, 9.2);
    print_array(tarr_dbl, tn_dbl, "Шаблон double после удаления");
    delete[] tarr_dbl;

    int tn_chr = 6;
    char* tarr_chr = new char[tn_chr]{ 'a', 'b', 'c', 'b', 'd', 'e' };
    print_array(tarr_chr, tn_chr, "Шаблон char до удаления (ключ 'b')");
    remove_by_key_tpl(tarr_chr, tn_chr, 'b');
    print_array(tarr_chr, tn_chr, "Шаблон char после удаления");
    delete[] tarr_chr;

    cout << "\n5. РЕШЕНИЕ УРАВНЕНИЯ МЕТОДОМ ИТЕРАЦИЙ\n";
    double x0 = 1.5; // Начальное приближение из отрезка [1; 2]
    double eps = 0.0001;
    int iterations = 0;
    double exact_root = 1.3077;

    double root = solve_iteration(phi, x0, eps, iterations);

    cout << fixed << setprecision(5);
    cout << "Уравнение: x - 2 + sin(1/x) = 0 на отрезке [1; 2]\n";
    cout << "Начальное приближение x0 = " << x0 << ", точность eps = " << eps << "\n";
    cout << "Вычисленный корень:   " << root << " (за " << iterations << " итераций)\n";
    cout << "Точное значение:      " << exact_root << "\n";
    cout << "Абсолютная погрешность: " << fabs(root - exact_root) << "\n";

    return 0;
}
