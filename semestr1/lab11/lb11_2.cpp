#include <iostream>
#include <clocale>
#include <windows.h>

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
    SStack sorted;
    while (!s_empty(st)) {
        int curr = s_pop(st);
        while (!s_empty(sorted) && sorted.top->data < curr) {
            s_push(st, s_pop(sorted));
        }
        s_push(sorted, curr);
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
    DStack sorted;
    while (!d_empty(st)) {
        int curr = d_pop(st);
        while (!d_empty(sorted) && sorted.top->data < curr) {
            d_push(st, d_pop(sorted));
        }
        d_push(sorted, curr);
    }
    while (!d_empty(sorted)) d_push(st, d_pop(sorted));
}

void d_clear(DStack& st) {
    while (!d_empty(st)) d_pop(st);
}

int main() {
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    int init_vals[] = { 30, 20, 50, 10, 40 };

    cout << "ОДНОНАПРАВЛЕННЫЙ СТЕК\n";
    SStack s_st;
    for (int v : init_vals) s_push(s_st, v);
    s_print(s_st, "1. Исходный стек");

    s_push(s_st, 5);
    s_push_bottom(s_st, 60);
    s_insert_at(s_st, 3, 99);
    s_print(s_st, "2. Вставка в вершину (5), дно (60) и по индексу 3 (99)");

    s_insert_before(s_st, 50, 45);
    s_insert_after(s_st, 50, 55);
    s_print(s_st, "3. Вставка перед 50 (45) и после 50 (55)");

    s_erase_k(s_st, 2, 3);
    s_print(s_st, "4а. Удаление 3 элементов с индекса 2");
    s_insert_k(s_st, 2, 2, 77);
    s_print(s_st, "4б. Вставка 2 элементов (77, 78) с индекса 2");

    s_insertion_sort(s_st);
    s_print(s_st, "5. После сортировки вставками");

    s_clear(s_st);
    s_print(s_st, "6. После очистки стека");

    cout << "\nДВУНАПРАВЛЕННЫЙ СТЕК\n";
    DStack d_st;
    for (int v : init_vals) d_push(d_st, v);
    d_print(d_st, "1. Исходный стек");

    d_push(d_st, 5);
    d_push_bottom(d_st, 60);
    d_insert_at(d_st, 3, 99);
    d_print(d_st, "2. Вставка в вершину (5), дно (60) и по индексу 3 (99)");

    d_insert_before(d_st, 50, 45);
    d_insert_after(d_st, 50, 55);
    d_print(d_st, "3. Вставка перед 50 (45) и после 50 (55)");

    d_erase_k(d_st, 2, 3);
    d_print(d_st, "4а. Удаление 3 элементов с индекса 2");
    d_insert_k(d_st, 2, 2, 77);
    d_print(d_st, "4б. Вставка 2 элементов (77, 78) с индекса 2");

    d_insertion_sort(d_st);
    d_print(d_st, "5. После сортировки вставками");

    d_clear(d_st);
    d_print(d_st, "6. После очистки стека");

    return 0;
}
