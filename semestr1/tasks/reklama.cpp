#include <iostream>
#include <iomanip>
#include <clocale>

using namespace std;

struct Advertising
{
    int ads;        // сколько объявлений показано посетителям
    double percent; // сколько процентов посетителей нажали
    double price;   // средний заработок за каждое нажатие
};

void printAdvertising(const Advertising& ad)
{
    double totalIncome = ad.ads * (ad.percent / 100.0) * ad.price;

    cout << "Показано объявлений: " << ad.ads << endl;
    cout << "Процент нажатий: " << ad.percent << "%" << endl;
    cout << "Средний заработок за клик: " << ad.price << endl;
    cout << fixed << setprecision(2);
    cout << "Общий доход: " << totalIncome << endl;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    Advertising ad;
    cout << "Сколько объявлений показано посетителям? ";
    cin >> ad.ads;
    cout << "Сколько процентов посетителей нажали на объявление? ";
    cin >> ad.percent;
    cout << "Сколько вы заработали в среднем за каждое нажатие? ";
    cin >> ad.price;
    cout << endl;

    printAdvertising(ad);

    return 0;
}
