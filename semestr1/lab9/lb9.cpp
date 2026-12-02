#include <iostream>
#include <clocale>
#include <stdio.h>
#include <string.h>
#include <windows.h>

using namespace std;

const int MAXLINE = 256;

// 1. Создание текстового файла F1
void create_f1(const char* fname, int lines_count) 
{
    FILE* f = fopen(fname, "w");
    char buf[MAXLINE];
    for (int i = 0; i < lines_count; i++) 
    {
        cout << "Строка " << i + 1 << ": ";
        fgets(buf, MAXLINE, stdin);
        fputs(buf, f);
    }

    fclose(f);
    cout << "\nФайл " << fname << " сформирован.\n";
}

// 2. Печать содержимого текстового файла
void print_file(const char* fname) 
{
    FILE* f = fopen(fname, "r");
    char buf[MAXLINE];
    int num = 1;

    cout << "\nСодержимое файла " << fname << "\n";
    while (fgets(buf, MAXLINE, f) != NULL) 
    {
        cout << num << ": " << buf;
        if (buf[strlen(buf) - 1] != '\n') 
        {
            cout << "\n";
        }
        num++;
    }
    cout << endl;

    fclose(f);
}

// 3. Копирование строк из F1 в F2 начиная с 4-й строки
void copy_from_4th(const char* src_name, const char* dst_name) 
{
    FILE* fin = fopen(src_name, "r");
    FILE* fout = fopen(dst_name, "w");
    char buf[MAXLINE];
    int line_num = 1;

    while (fgets(buf, MAXLINE, fin) != NULL) 
    {
        if (line_num >= 4) 
        {
            fputs(buf, fout);
        }
        line_num++;
    }

    fclose(fin);
    fclose(fout);
    cout << "Строки начиная с 4-й скопированы из " << src_name << " в " << dst_name << ".\n";
}

// 4. Подсчет количества символов в последнем слове файла F2
int count_last_word_len(const char* fname) 
{
    FILE* f = fopen(fname, "r");
    char buf[MAXLINE];
    char last_line[MAXLINE] = "";

    while (fgets(buf, MAXLINE, f) != NULL) 
    {
        strcpy(last_line, buf);
    }
    fclose(f);

    int idx = strlen(last_line) - 1;

    // Пропускаем пробелы и перенос строки в конце
    while (idx >= 0 && (last_line[idx] == ' ' || last_line[idx] == '\n' || last_line[idx] == '\r')) 
    {
        idx--;
    }

    // Считаем длину последнего слова
    int word_len = 0;
    while (idx >= 0 && last_line[idx] != ' ') 
    {
        word_len++;
        idx--;
    }

    return word_len;
}

int main() 
{
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    const char* f1_name = "f1.txt";
    const char* f2_name = "f2.txt";
    int n;

    cout << "Введите количество строк для файла F1: ";
    cin >> n;
    cin.ignore();

    create_f1(f1_name, n);
    print_file(f1_name);

    copy_from_4th(f1_name, f2_name);
    print_file(f2_name);

    int len = count_last_word_len(f2_name);
    cout << "Количество символов в последнем слове файла F2: " << len << "\n";

    return 0;
}