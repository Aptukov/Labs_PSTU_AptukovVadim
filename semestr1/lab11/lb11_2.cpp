#include <iostream>
#include <clocale>
#include <windows.h>
#include <vector>

using namespace std;

// ОДНОНАПРАВЛЕННЫЙ СТЕК
struct SNode {
    int data;
    SNode* next;
};

struct SStack {
    SNode* top = nullptr;
};

bool s_empty(const SStack& st) { return st.top == nullptr; }

void s_push(SStack& st, int val) {
    st.top = new SNode{ val, st.top };
}

int s_pop(SStack& st) {
    if (s_empty(st)) return -1;
    SNode* tmp = st.top;
    int val = tmp->data;
    st.top = st.top->next;
    delete tmp;
    return val;
}

void s_print(SStack& st, const char* msg) {
    cout << msg << " (от вершины): ";
    if (s_empty(st)) {
        cout << "[пусто]\n";
        return;
    }
    SStack tmp;
    while (!s_empty(st)) {
        int v = s_pop(st);
        cout << v << (st.top ? " -> " : "");
        s_push(tmp, v);
    }
    while (!s_empty(tmp)) s_push(st, s_pop(tmp));
    cout << "\n";
}

void s_push_bottom(SStack& st, int val) {
    SStack tmp;
    while (!s_empty(st)) s_push(tmp, s_pop(st));
    s_push(st, val);
    while (!s_empty(tmp)) s_push(st, s_pop(tmp));
}

void s_insert_at(SStack& st, int idx, int val) {
    SStack tmp;
    for (int i = 0; i < idx && !s_empty(st); i++) s_push(tmp, s_pop(st));
    s_push(st, val);
    while (!s_empty(tmp)) s_push(st, s_pop(tmp));
}

void s_insert_before(SStack& st, int target, int val) {
    SStack tmp;
    while (!s_empty(st) && st.top->data != target) s_push(tmp, s_pop(st));
    if (!s_empty(st)) s_push(st, val);
    while (!s_empty(tmp)) s_push(st, s_pop(tmp));
}

void s_insert_after(SStack& st, int target, int val) {
    SStack tmp;
    while (!s_empty(st) && st.top->data != target) s_push(tmp, s_pop(st));
    if (!s_empty(st)) {
        s_push(tmp, s_pop(st));
        s_push(st, val);
    }
    while (!s_empty(tmp)) s_push(st, s_pop(tmp));
}

void s_erase_k(SStack& st, int idx, int k) {
    SStack tmp;
    for (int i = 0; i < idx && !s_empty(st); i++) s_push(tmp, s_pop(st));
    for (int i = 0; i < k && !s_empty(st); i++) s_pop(st);
    while (!s_empty(tmp)) s_push(st, s_pop(tmp));
}

void s_insert_k(SStack& st, int idx, int k, int start_val) {
    for (int i = 0; i < k; i++) s_insert_at(st, idx + i, start_val + i);
}

void s_insertion_sort(SStack& st) {
    cout << "  Ход сортировки вставками (однонаправленный стек):\n";
    SStack sorted;
    int step = 1;
    while (!s_empty(st)) {
        int curr = s_pop(st);
        while (!s_empty(sorted) && sorted.top->data < curr) {
            s_push(st, s_pop(sorted));
        }
        s_push(sorted, curr);
        cout << "  Шаг " << step++ << " (вставлен элемент " << curr << "): ";
        s_print(sorted, "отсортированная часть");
    }
    while (!s_empty(sorted)) s_push(st, s_pop(sorted));
}

void s_clear(SStack& st) {
    while (!s_empty(st)) s_pop(st);
}

// ДВУНАПРАВЛЕННЫЙ СТЕК 
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

struct DStack {
    DNode* top = nullptr;
};

bool d_empty(const DStack& st) { return st.top == nullptr; }

void d_push(DStack& st, int val) {
    DNode* node = new DNode{ val, nullptr, st.top };
    if (st.top) st.top->prev = node;
    st.top = node;
}

int d_pop(DStack& st) {
    if (d_empty(st)) return -1;
    DNode* tmp = st.top;
    int val = tmp->data;
    st.top = st.top->next;
    if (st.top) st.top->prev = nullptr;
    delete tmp;
    return val;
}

void d_print(DStack& st, const char* msg) {
    cout << msg << " (от вершины): ";
    if (d_empty(st)) {
        cout << "[пусто]\n";
        return;
    }
    DStack tmp;
    while (!d_empty(st)) {
        int v = d_pop(st);
        cout << v << (st.top ? " <-> " : "");
        d_push(tmp, v);
    }
    while (!d_empty(tmp)) d_push(st, d_pop(tmp));
    cout << "\n";
}

void d_push_bottom(DStack& st, int val) {
    DStack tmp;
    while (!d_empty(st)) d_push(tmp, d_pop(st));
    d_push(st, val);
    while (!d_empty(tmp)) d_push(st, d_pop(tmp));
}

void d_insert_at(DStack& st, int idx, int val) {
    DStack tmp;
    for (int i = 0; i < idx && !d_empty(st); i++) d_push(tmp, d_pop(st));
    d_push(st, val);
    while (!d_empty(tmp)) d_push(st, d_pop(tmp));
}

void d_insert_before(DStack& st, int target, int val) {
    DStack tmp;
    while (!d_empty(st) && st.top->data != target) d_push(tmp, d_pop(st));
    if (!d_empty(st)) d_push(st, val);
    while (!d_empty(tmp)) d_push(st, d_pop(tmp));
}

void d_insert_after(DStack& st, int target, int val) {
    DStack tmp;
    while (!d_empty(st) && st.top->data != target) d_push(tmp, d_pop(st));
    if (!d_empty(st)) {
        d_push(tmp, d_pop(st));
        d_push(st, val);
    }
    while (!d_empty(tmp)) d_push(st, d_pop(tmp));
}

void d_erase_k(DStack& st, int idx, int k) {
    DStack tmp;
    for (int i = 0; i < idx && !d_empty(st); i++) d_push(tmp, d_pop(st));
    for (int i = 0; i < k && !d_empty(st); i++) d_pop(st);
    while (!d_empty(tmp)) d_push(st, d_pop(tmp));
}

void d_insert_k(DStack& st, int idx, int k, int start_val) {
    for (int i = 0; i < k; i++) d_insert_at(st, idx + i, start_val + i);
}

void d_insertion_sort(DStack& st) {
    cout << "  Ход сортировки вставками (двунаправленный стек):\n";
    DStack sorted;
    int step = 1;
    while (!d_empty(st)) {
        int curr = d_pop(st);
        while (!d_empty(sorted) && sorted.top->data < curr) {
            d_push(st, d_pop(sorted));
        }
        d_push(sorted, curr);
        cout << "  Шаг " << step++ << " (вставлен элемент " << curr << "): ";
        d_print(sorted, "отсортированная часть");
    }
    while (!d_empty(sorted)) d_push(st, d_pop(sorted));
}

void d_clear(DStack& st) {
    while (!d_empty(st)) d_pop(st);
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите количество начальных элементов стека: ";
    cin >> n;
    vector<int> init_vals(n);
    cout << "Введите " << n << " элементов через пробел: ";
    for (int i = 0; i < n; i++) cin >> init_vals[i];

    int val_top, val_bottom, idx_at, val_at;
    cout << "Введите значение для вставки в вершину: ";
    cin >> val_top;
    cout << "Введите значение для вставки в дно: ";
    cin >> val_bottom;
    cout << "Введите индекс и значение для вставки (через пробел): ";
    cin >> idx_at >> val_at;

    int target_el, val_before, val_after;
    cout << "Введите опорный элемент, значение ДО него и значение ПОСЛЕ него (через пробел): ";
    cin >> target_el >> val_before >> val_after;

    int idx_erase, k_erase;
    cout << "Введите индекс начала удаления и количество элементов (через пробел): ";
    cin >> idx_erase >> k_erase;

    int idx_ins_k, k_ins, start_val_k;
    cout << "Введите индекс вставки, количество элементов и начальное значение (через пробел): ";
    cin >> idx_ins_k >> k_ins >> start_val_k;

    cout << "\nОДНОНАПРАВЛЕННЫЙ СТЕК\n";
    SStack s_st;
    for (int v : init_vals) s_push(s_st, v);
    s_print(s_st, "1. Исходный стек");

    s_push(s_st, val_top);
    s_push_bottom(s_st, val_bottom);
    s_insert_at(s_st, idx_at, val_at);
    s_print(s_st, "2. После вставки в вершину, дно и по индексу");

    s_insert_before(s_st, target_el, val_before);
    s_insert_after(s_st, target_el, val_after);
    s_print(s_st, "3. После вставки до и после опорного элемента");

    s_erase_k(s_st, idx_erase, k_erase);
    s_print(s_st, "4а. После удаления группы элементов");
    s_insert_k(s_st, idx_ins_k, k_ins, start_val_k);
    s_print(s_st, "4б. После вставки группы элементов");

    cout << "5. Сортировка вставками:\n";
    s_insertion_sort(s_st);
    s_print(s_st, "Итог после сортировки");

    s_clear(s_st);
    s_print(s_st, "6. После очистки стека");

    cout << "\nДВУНАПРАВЛЕННЫЙ СТЕК\n";
    DStack d_st;
    for (int v : init_vals) d_push(d_st, v);
    d_print(d_st, "1. Исходный стек");

    d_push(d_st, val_top);
    d_push_bottom(d_st, val_bottom);
    d_insert_at(d_st, idx_at, val_at);
    d_print(d_st, "2. После вставки в вершину, дно и по индексу");

    d_insert_before(d_st, target_el, val_before);
    d_insert_after(d_st, target_el, val_after);
    d_print(d_st, "3. После вставки до и после опорного элемента");

    d_erase_k(d_st, idx_erase, k_erase);
    d_print(d_st, "4а. После удаления группы элементов");
    d_insert_k(d_st, idx_ins_k, k_ins, start_val_k);
    d_print(d_st, "4б. После вставки группы элементов");

    cout << "5. Сортировка вставками:\n";
    d_insertion_sort(d_st);
    d_print(d_st, "Итог после сортировки");

    d_clear(d_st);
    d_print(d_st, "6. После очистки стека");

    return 0;
}

/*

5
30 20 50 10 40
5
60
3 99
50 45 55
2 3
2 2 77

*/