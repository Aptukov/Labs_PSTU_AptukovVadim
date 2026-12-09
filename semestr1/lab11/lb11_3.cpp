#include <iostream>
#include <clocale>
#include <windows.h>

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
    SQueue sorted;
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
    DQueue sorted;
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
    }
    while (!dq_empty(sorted)) dq_enqueue(q, dq_dequeue(sorted));
}

void dq_clear(DQueue& q) {
    while (!dq_empty(q)) dq_dequeue(q);
}

int main() {
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    int init_vals[] = { 40, 10, 50, 20, 30 };

    cout << "ОДНОНАПРАВЛЕННАЯ ОЧЕРЕДЬ\n";
    SQueue s_q;
    for (int v : init_vals) sq_enqueue(s_q, v);
    sq_print(s_q, "1. Исходная очередь");

    sq_push_front(s_q, 5);
    sq_enqueue(s_q, 60);
    sq_insert_at(s_q, 3, 99);
    sq_print(s_q, "2. Вставка в начало (5), конец (60) и по индексу 3 (99)");

    sq_insert_before(s_q, 50, 45);
    sq_insert_after(s_q, 50, 55);
    sq_print(s_q, "3. Вставка перед 50 (45) и после 50 (55)");

    sq_erase_k(s_q, 2, 3);
    sq_print(s_q, "4а. Удаление 3 элементов с индекса 2");
    sq_insert_k(s_q, 2, 2, 77);
    sq_print(s_q, "4б. Вставка 2 элементов (77, 78) с индекса 2");

    sq_insertion_sort(s_q);
    sq_print(s_q, "5. После сортировки вставками");

    sq_clear(s_q);
    sq_print(s_q, "6. После очистки очереди");

    cout << "\nДВУНАПРАВЛЕННАЯ ОЧЕРЕДЬ\n";
    DQueue d_q;
    for (int v : init_vals) dq_enqueue(d_q, v);
    dq_print(d_q, "1. Исходная очередь");

    dq_push_front(d_q, 5);
    dq_enqueue(d_q, 60);
    dq_insert_at(d_q, 3, 99);
    dq_print(d_q, "2. Вставка в начало (5), конец (60) и по индексу 3 (99)");

    dq_insert_before(d_q, 50, 45);
    dq_insert_after(d_q, 50, 55);
    dq_print(d_q, "3. Вставка перед 50 (45) и после 50 (55)");

    dq_erase_k(d_q, 2, 3);
    dq_print(d_q, "4а. Удаление 3 элементов с индекса 2");
    dq_insert_k(d_q, 2, 2, 77);
    dq_print(d_q, "4б. Вставка 2 элементов (77, 78) с индекса 2");

    dq_insertion_sort(d_q);
    dq_print(d_q, "5. После сортировки вставками");

    dq_clear(d_q);
    dq_print(d_q, "6. После очистки очереди");

    return 0;
}