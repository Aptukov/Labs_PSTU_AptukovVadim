#include <iostream>
#include <clocale>

using namespace std;

struct Node {
    int data;
    Node* next_ptr;
};

struct Stack {
    Node* head;
    int size;
};

void SetNode(Node*& temp, int data, Node* next_ptr) {
    temp = new Node;
    temp->data = data;
    temp->next_ptr = next_ptr;
}

void Push(Stack& MyStack, const int& data) {
    Node* new_node;
    SetNode(new_node, data, MyStack.head);
    MyStack.head = new_node;
    MyStack.size++;
    return;
}

void Pop(Stack& MyStack) {
    if (MyStack.head != nullptr) {
        Node* delete_element = MyStack.head;
        MyStack.head = MyStack.head->next_ptr;
        delete delete_element;
        MyStack.size--;
    }
    return;
}

void ClearStack(Stack& MyStack) {
    while (MyStack.head != NULL) {
        Node* delete_element = MyStack.head;
        MyStack.head = MyStack.head->next_ptr;
        delete delete_element;
        MyStack.size--;
    }
    return;
}

int main() {
    setlocale(LC_ALL, "RUS");

    Stack MyStack;
    MyStack.head = nullptr;
    MyStack.size = 0;

    char data;
    int n;
    bool f = false;

    cout << "Количество символов: "; // 12
    cin >> n;
    cout << "Строка: "; // ({[]}){}([])

    for (int i = 1; i <= n; i++) {
        cin >> data;
        if (data == '(' || data == '[' || data == '{') {
            Push(MyStack, data);
            f = true;
        }
        if (MyStack.head != NULL) {
            if ((data == ')' && MyStack.head->data == '(') ||
                (data == ']' && MyStack.head->data == '[') ||
                (data == '}' && MyStack.head->data == '{')) {
                Pop(MyStack);
            }
        }
    }
    if (MyStack.head == NULL && f == true) {
        cout << "Скобки расположены верно" << endl;
    } else {
        cout << "Скобки расположены неверно" << endl;
    }
    ClearStack(MyStack);
    return 0;
}
