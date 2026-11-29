#include <iostream>
#include <string>
#include <iomanip>
#include <clocale>
#include <windows.h>

using namespace std;

struct Worker
{
    string fio;   // ФИО работника
    int days;     // отработанные дни
    double pay;   // оплата за день
    double bonus; // премия
};

void printSalary(const Worker& w)
{
    double totalSalary = w.days * w.pay + w.bonus;

    cout << "ФИО работника: " << w.fio << endl;
    cout << "Отработанные дни: " << w.days << endl;
    cout << "Оплата за день: " << w.pay << endl;
    cout << "Премия: " << w.bonus << endl;
    cout << fixed << setprecision(2);
    cout << "Итоговая зарплата: " << totalSalary << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);       // Включаем ввод кириллицы
    SetConsoleOutputCP(1251); // Включаем вывод кириллицы

    Worker w;
    cout << "Введите ФИО работника: ";
    getline(cin, w.fio);
    cout << "Введите количество отработанных дней: ";
    cin >> w.days;
    cout << "Введите оплату за день: ";
    cin >> w.pay;
    cout << "Введите размер премии: ";
    cin >> w.bonus;
    cout << endl;

    printSalary(w);

    return 0;
}
