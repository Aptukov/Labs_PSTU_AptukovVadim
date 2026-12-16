#include <iostream>
#include <clocale>
#include <windows.h>
#include <vector>

using namespace std;

// ОДНОНАПРАВЛЕННАЯ ОЧЕРЕДЬ
struct SNode {
    int data;
    SNode* next;
};

struct SQueue {
    SNode* head = nullptr;
    SNode* tail = nullptr;
    int size = 0;
};

bool sq_empty(const SQueue& q) { return q.head == nullptr; }

void sq_enqueue(SQueue& q, int val) {
    SNode* node = new SNode{ val, nullptr };
    if (sq_empty(q)) q.head = q.tail = node;
    else {
        q.tail->next = node;
        q.tail = node;
    }
    q.size++;
}

int sq_dequeue(SQueue& q) {
    if (sq_empty(q)) return -1;
    SNode* tmp = q.head;
    int val = tmp->data;
    q.head = q.head->next;
    if (!q.head) q.tail = nullptr;
    delete tmp;
    q.size--;
    return val;
}

void sq_print(SQueue& q, const char* msg) {
    cout << msg << ": ";
    if (sq_empty(q)) {
        cout << "[пусто]\n";
        return;
    }
    int n = q.size;
    for (int i = 0; i < n; i++) {
        int v = sq_dequeue(q);
        cout << v << (i < n - 1 ? " -> " : "");
        sq_enqueue(q, v);
    }
    cout << "\n";
}

void sq_push_front(SQueue& q, int val) {
    int n = q.size;
    sq_enqueue(q, val);
    for (int i = 0; i < n; i++) sq_enqueue(q, sq_dequeue(q));
}

void sq_insert_at(SQueue& q, int idx, int val) {
    int n = q.size;
    if (idx >= n) {
        sq_enqueue(q, val);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (i == idx) sq_enqueue(q, val);
        sq_enqueue(q, sq_dequeue(q));
    }
}

void sq_insert_before(SQueue& q, int target, int val) {
    int n = q.size;
    bool inserted = false;
    for (int i = 0; i < n; i++) {
        int v = sq_dequeue(q);
        if (!inserted && v == target) {
            sq_enqueue(q, val);
            inserted = true;
        }
        sq_enqueue(q, v);
    }
}

void sq_insert_after(SQueue& q, int target, int val) {
    int n = q.size;
    bool inserted = false;
    for (int i = 0; i < n; i++) {
        int v = sq_dequeue(q);
        sq_enqueue(q, v);
        if (!inserted && v == target) {
            sq_enqueue(q, val);
            inserted = true;
        }
    }
}

void sq_erase_k(SQueue& q, int idx, int k) {
    int n = q.size;
    for (int i = 0; i < n; i++) {
        int v = sq_dequeue(q);
        if (i < idx || i >= idx + k) sq_enqueue(q, v);
    }
}

void sq_insert_k(SQueue& q, int idx, int k, int start_val) {
    for (int i = 0; i < k; i++) sq_insert_at(q, idx + i, start_val + i);
}

void sq_insertion_sort(SQueue& q) {
    cout << "  Ход сортировки вставками (однонаправленная очередь):\n";
    SQueue sorted;
    int step = 1;
    while (!sq_empty(q)) {
        int curr = sq_dequeue(q);
        int n = sorted.size;
        bool placed = false;
        for (int i = 0; i < n; i++) {
            int s_val = sq_dequeue(sorted);
            if (!placed && curr < s_val) {
                sq_enqueue(sorted, curr);
                placed = true;
            }
            sq_enqueue(sorted, s_val);
        }
        if (!placed) sq_enqueue(sorted, curr);
        cout << "  Шаг " << step++ << " (вставлен элемент " << curr << "): ";
        sq_print(sorted, "отсортированная часть");
    }
    while (!sq_empty(sorted)) sq_enqueue(q, sq_dequeue(sorted));
}

void sq_clear(SQueue& q) {
    while (!sq_empty(q)) sq_dequeue(q);
}

// ДВУНАПРАВЛЕННАЯ ОЧЕРЕДЬ
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

struct DQueue {
    DNode* head = nullptr;
    DNode* tail = nullptr;
    int size = 0;
};

bool dq_empty(const DQueue& q) { return q.head == nullptr; }

void dq_enqueue(DQueue& q, int val) {
    DNode* node = new DNode{ val, q.tail, nullptr };
    if (dq_empty(q)) q.head = q.tail = node;
    else {
        q.tail->next = node;
        q.tail = node;
    }
    q.size++;
}

int dq_dequeue(DQueue& q) {
    if (dq_empty(q)) return -1;
    DNode* tmp = q.head;
    int val = tmp->data;
    q.head = q.head->next;
    if (q.head) q.head->prev = nullptr;
    else q.tail = nullptr;
    delete tmp;
    q.size--;
    return val;
}

void dq_print(DQueue& q, const char* msg) {
    cout << msg << ": ";
    if (dq_empty(q)) {
        cout << "[пусто]\n";
        return;
    }
    int n = q.size;
    for (int i = 0; i < n; i++) {
        int v = dq_dequeue(q);
        cout << v << (i < n - 1 ? " <-> " : "");
        dq_enqueue(q, v);
    }
    cout << "\n";
}

void dq_push_front(DQueue& q, int val) {
    int n = q.size;
    dq_enqueue(q, val);
    for (int i = 0; i < n; i++) dq_enqueue(q, dq_dequeue(q));
}

void dq_insert_at(DQueue& q, int idx, int val) {
    int n = q.size;
    if (idx >= n) {
        dq_enqueue(q, val);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (i == idx) dq_enqueue(q, val);
        dq_enqueue(q, dq_dequeue(q));
    }
}

void dq_insert_before(DQueue& q, int target, int val) {
    int n = q.size;
    bool inserted = false;
    for (int i = 0; i < n; i++) {
        int v = dq_dequeue(q);
        if (!inserted && v == target) {
            dq_enqueue(q, val);
            inserted = true;
        }
        dq_enqueue(q, v);
    }
}

void dq_insert_after(DQueue& q, int target, int val) {
    int n = q.size;
    bool inserted = false;
    for (int i = 0; i < n; i++) {
        int v = dq_dequeue(q);
        dq_enqueue(q, v);
        if (!inserted && v == target) {
            dq_enqueue(q, val);
            inserted = true;
        }
    }
}

void dq_erase_k(DQueue& q, int idx, int k) {
    int n = q.size;
    for (int i = 0; i < n; i++) {
        int v = dq_dequeue(q);
        if (i < idx || i >= idx + k) dq_enqueue(q, v);
    }
}

void dq_insert_k(DQueue& q, int idx, int k, int start_val) {
    for (int i = 0; i < k; i++) dq_insert_at(q, idx + i, start_val + i);
}

void dq_insertion_sort(DQueue& q) {
    cout << "  Ход сортировки вставками (двунаправленная очередь):\n";
    DQueue sorted;
    int step = 1;
    while (!dq_empty(q)) {
        int curr = dq_dequeue(q);
        int n = sorted.size;
        bool placed = false;
        for (int i = 0; i < n; i++) {
            int s_val = dq_dequeue(sorted);
            if (!placed && curr < s_val) {
                dq_enqueue(sorted, curr);
                placed = true;
            }
            dq_enqueue(sorted, s_val);
        }
        if (!placed) dq_enqueue(sorted, curr);
        cout << "  Шаг " << step++ << " (вставлен элемент " << curr << "): ";
        dq_print(sorted, "отсортированная часть");
    }
    while (!dq_empty(sorted)) dq_enqueue(q, dq_dequeue(sorted));
}

void dq_clear(DQueue& q) {
    while (!dq_empty(q)) dq_dequeue(q);
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите количество начальных элементов очереди: ";
    cin >> n;
    vector<int> init_vals(n);
    cout << "Введите " << n << " элементов через пробел: ";
    for (int i = 0; i < n; i++) cin >> init_vals[i];

    int val_front, val_back, idx_at, val_at;
    cout << "Введите значение для вставки в начало: ";
    cin >> val_front;
    cout << "Введите значение для вставки в конец: ";
    cin >> val_back;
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

    cout << "\nОДНОНАПРАВЛЕННАЯ ОЧЕРЕДЬ\n";
    SQueue s_q;
    for (int v : init_vals) sq_enqueue(s_q, v);
    sq_print(s_q, "1. Исходная очередь");

    sq_push_front(s_q, val_front);
    sq_enqueue(s_q, val_back);
    sq_insert_at(s_q, idx_at, val_at);
    sq_print(s_q, "2. После вставки в начало, конец и по индексу");

    sq_insert_before(s_q, target_el, val_before);
    sq_insert_after(s_q, target_el, val_after);
    sq_print(s_q, "3. После вставки до и после опорного элемента");

    sq_erase_k(s_q, idx_erase, k_erase);
    sq_print(s_q, "4а. После удаления группы элементов");
    sq_insert_k(s_q, idx_ins_k, k_ins, start_val_k);
    sq_print(s_q, "4б. После вставки группы элементов");

    cout << "5. Сортировка вставками:\n";
    sq_insertion_sort(s_q);
    sq_print(s_q, "Итог после сортировки");

    sq_clear(s_q);
    sq_print(s_q, "6. После очистки очереди");

    cout << "\nДВУНАПРАВЛЕННАЯ ОЧЕРЕДЬ\n";
    DQueue d_q;
    for (int v : init_vals) dq_enqueue(d_q, v);
    dq_print(d_q, "1. Исходная очередь");

    dq_push_front(d_q, val_front);
    dq_enqueue(d_q, val_back);
    dq_insert_at(d_q, idx_at, val_at);
    dq_print(d_q, "2. После вставки в начало, конец и по индексу");

    dq_insert_before(d_q, target_el, val_before);
    dq_insert_after(d_q, target_el, val_after);
    dq_print(d_q, "3. После вставки до и после опорного элемента");

    dq_erase_k(d_q, idx_erase, k_erase);
    dq_print(d_q, "4а. После удаления группы элементов");
    dq_insert_k(d_q, idx_ins_k, k_ins, start_val_k);
    dq_print(d_q, "4б. После вставки группы элементов");

    cout << "5. Сортировка вставками:\n";
    dq_insertion_sort(d_q);
    dq_print(d_q, "Итог после сортировки");

    dq_clear(d_q);
    dq_print(d_q, "6. После очистки очереди");

    return 0;
}

/*

5
40 10 50 20 30
5
60
3 99
50 45 55
2 3
2 2 77

*/