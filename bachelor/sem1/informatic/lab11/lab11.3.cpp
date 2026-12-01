#include <iostream>
#include <clocale>
using namespace std;

struct QueueNode {
    int data;
    QueueNode* next;
};

struct Queue {
    QueueNode* head;
    QueueNode* tail;
};

// Инициализация пустой очереди
void initQueue(Queue& q) {
    q.head = nullptr;
    q.tail = nullptr;
}

// Проверка очереди на пустоту
bool isEmpty(const Queue& q) {
    return q.head == nullptr;
}

// Печать очереди (от головы к хвосту)
void printQueue(const Queue& q) {
    if (q.head == nullptr) {
        cout << "Очередь пустая" << endl;
        return;
    }
    cout << "[Голова] ";
    QueueNode* curr = q.head;
    while (curr != nullptr) {
        cout << curr->data << " -> ";
        curr = curr->next;
    }
    cout << "[Хвост]" << endl;
}

// Добавление элемента в хвост очереди
void enqueue(Queue& q, int val) {
    QueueNode* newNode = new QueueNode{ val, nullptr };
    if (q.tail == nullptr) {
        q.head = newNode;
        q.tail = newNode;
    }
    else {
        q.tail->next = newNode;
        q.tail = newNode;
    }
}

// Извлечение элемента из головы очереди
int dequeue(Queue& q) {
    if (q.head == nullptr) return -1;
    QueueNode* temp = q.head;
    int val = temp->data;
    q.head = q.head->next;
    if (q.head == nullptr) {
        q.tail = nullptr;
    }
    delete temp;
    return val;
}

// Создание очереди из массива
void createQueue(Queue& q, const int arr[], int n) {
    initQueue(q);
    for (int i = 0; i < n; i++) {
        enqueue(q, arr[i]);
    }
}

// Вставка элемента по заданному индексу от головы очереди (0 — в самое начало)
void insertAtQueue(Queue& q, int index, int val) {
    Queue tempQ;
    initQueue(tempQ);

    // Перекладываем первые index элементов во временную очередь
    for (int i = 0; i < index && q.head != nullptr; i++) {
        enqueue(tempQ, dequeue(q));
    }
    // Добавляем новый элемент
    enqueue(tempQ, val);
    // Перекладываем оставшийся хвост исходной очереди
    while (q.head != nullptr) {
        enqueue(tempQ, dequeue(q));
    }
    // Возвращаем все элементы обратно в исходную очередь
    while (tempQ.head != nullptr) {
        enqueue(q, dequeue(tempQ));
    }
}

// Добавление перед элементом с заданным индексом
void insertBeforeQueue(Queue& q, int index, int val) {
    insertAtQueue(q, index, val);
}

// Добавление после элемента с заданным индексом
void insertAfterQueue(Queue& q, int index, int val) {
    if (q.head == nullptr || index < 0) {
        insertAtQueue(q, 0, val);
        return;
    }
    insertAtQueue(q, index + 1, val);
}

// Удаление k элементов, начиная с заданного индекса от головы
void deleteKQueue(Queue& q, int index, int k) {
    Queue tempQ;
    initQueue(tempQ);

    // Сохраняем элементы до индекса index
    for (int i = 0; i < index && q.head != nullptr; i++) {
        enqueue(tempQ, dequeue(q));
    }
    // Пропускаем/удаляем k элементов
    for (int count = 0; count < k && q.head != nullptr; count++) {
        dequeue(q);
    }
    // Перекладываем оставшиеся элементы
    while (q.head != nullptr) {
        enqueue(tempQ, dequeue(q));
    }
    // Возвращаем всё обратно в исходную очередь
    while (tempQ.head != nullptr) {
        enqueue(q, dequeue(tempQ));
    }
}

// Добавление k элементов, начиная с заданного индекса от головы
void insertKQueue(Queue& q, int index, const int arr[], int k) {
    for (int i = 0; i < k; i++) {
        insertAtQueue(q, index + i, arr[i]);
    }
}

// Сортировка очереди методом вставки по возрастанию от головы к хвосту
void insertionSortQueue(Queue& q) {
    Queue sortedQ;
    initQueue(sortedQ);

    while (q.head != nullptr) {
        int curr = dequeue(q);
        Queue tempQ;
        initQueue(tempQ);

        // Перекладываем элементы из sortedQ, которые меньше текущего
        while (sortedQ.head != nullptr && sortedQ.head->data < curr) {
            enqueue(tempQ, dequeue(sortedQ));
        }
        // Вставляем текущий элемент на его место
        enqueue(tempQ, curr);
        // Перекладываем оставшиеся (большие или равные) элементы из sortedQ
        while (sortedQ.head != nullptr) {
            enqueue(tempQ, dequeue(sortedQ));
        }
        // Возвращаем обновлённую отсортированную последовательность в sortedQ
        while (tempQ.head != nullptr) {
            enqueue(sortedQ, dequeue(tempQ));
        }
    }

    // Переносим отсортированные элементы обратно в исходную очередь
    while (sortedQ.head != nullptr) {
        enqueue(q, dequeue(sortedQ));
    }
}

// Полная очистка очереди
void clearQueue(Queue& q) {
    while (q.head != nullptr) {
        dequeue(q);
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int initArr[] = { 40, 10, 50, 20, 30 };
    int addBatch[] = { 77, 88 }; // k = 2 элемента для вставки

    cout << "=== РАБОТА С ОЧЕРЕДЬЮ (FIFO) ===" << endl;
    Queue q;
    createQueue(q, initArr, 5);
    cout << "Исходная очередь:                       ";
    printQueue(q);

    enqueue(q, 60);
    cout << "После добавления 60 в хвост (enqueue):  ";
    printQueue(q);

    int removed = dequeue(q);
    cout << "После извлечения из головы (dequeue=" << removed << "):";
    printQueue(q);

    insertAtQueue(q, 2, 99);
    cout << "После вставки 99 по индексу 2:          ";
    printQueue(q);

    insertBeforeQueue(q, 2, 11);
    cout << "После вставки 11 ПЕРЕД индексом 2:      ";
    printQueue(q);

    insertAfterQueue(q, 2, 22);
    cout << "После вставки 22 ПОСЛЕ индекса 2:       ";
    printQueue(q);

    deleteKQueue(q, 2, 3);
    cout << "После удаления k=3 эл. с индекса 2:     ";
    printQueue(q);

    insertKQueue(q, 2, addBatch, 2);
    cout << "После вставки k=2 эл. (77, 88) с инд. 2:";
    printQueue(q);

    insertionSortQueue(q);
    cout << "После сортировки вставками:             ";
    printQueue(q);

    clearQueue(q);
    cout << "После очистки очереди:                  ";
    printQueue(q);

    return 0;
}