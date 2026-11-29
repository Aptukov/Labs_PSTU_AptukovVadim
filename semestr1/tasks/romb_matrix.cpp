#include <iostream>
#include <algorithm>
#include <clocale>
#include <cstdlib>
#include <ctime>

using namespace std;

// Функция первоначального заполнения массива случайными числами
void fillRandom(int**& array, int& size1, int& size2)
{
    for (int i = 0; i < size1; i++)
    {
        for (int j = 0; j < size2; j++)
        {
            array[i][j] = rand() % 90 + 10; // Случайные числа от 0 до 9
        }
    }
}

// Функция выделения самого большого ромба единицами (остальное — нулями)
void makeRhombus(int**& array, int& size1, int& size2)
{
    int r = min({ size1, size2, size1 - (size1 - 1) % 2, size2 - (size2 - 1) % 2 });

    // Сначала заменяем все случайные числа нулями
    for (int i = 0; i < size1; i++)
    {
        for (int j = 0; j < size2; j++)
        {
            array[i][j] = 0;
        }
    }

    int l = 0;
    int j = 0;
    for (int i = 0; i < (r / 2) + 1; i++)
    {
        for (int k = 0; k < (r / 2) - i; k++)
        {
            array[i][j++] = 0;
        }
        for (int k = 0; k < i * 2 + 1; k++)
        {
            array[i][j++] = 1;
        }
        for (int k = 0; k < (r / 2) - i; k++) // Убрана лишняя точка с запятой
        {
            array[i][j++] = 0;
        }

        j = 0;
        l = i;
    }

    for (int i = l + 1; i < r; i++)
    {
        l--;
        for (int k = 0; k < r; k++)
        {
            array[i][k] = array[l][k]; // Безопасное копирование по индексу k
        }
    }
}

// Функция вывода массива с пробелами между элементами
void printArray(int**& array, int& size1, int& size2)
{
    for (int i = 0; i < size1; i++)
    {
        for (int j = 0; j < size2; j++)
        {
            cout << array[i][j] << " ";
        }
        cout << '\n';
    }
}

int main()
{
    setlocale(LC_ALL, "ru");
    srand(time(0)); // Инициализация генератора случайных чисел

    cout << "Введите первый размер: ";
    int size1;
    cin >> size1;

    cout << "Введите второй размер: ";
    int size2;
    cin >> size2;

    int** array = new int* [size1];
    for (int i = 0; i < size1; i++)
    {
        array[i] = new int[size2];
    }

    // 1. Заполняем случайными числами и выводим
    fillRandom(array, size1, size2);
    cout << "\nИсходный массив со случайными числами:\n";
    printArray(array, size1, size2);

    // 2. Выделяем ромб единицами и снова выводим
    makeRhombus(array, size1, size2);
    cout << "\nИзмененный массив (самый большой ромб):\n";
    printArray(array, size1, size2);

    // Освобождение памяти
    for (int i = 0; i < size1; i++)
    {
        delete[] array[i];
    }
    delete[] array;

    return 0;
}
