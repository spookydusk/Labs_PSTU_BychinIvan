#include <iostream>
#include <clocale>
using namespace std;

// 1. Однонаправленный список
struct SNode
{
    int data;
    SNode* next;
};

// Печать однонаправленного списка
void printSList(SNode* head)
{
    if (head == nullptr)
    {
        cout << "Список пустой" << endl;
        return;
    }
    SNode* curr = head;
    while (curr != nullptr)
    {
        cout << curr->data << " -> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

// Вспомогательная печать элементов однонаправленного списка в строку (для шагов сортировки)
void printSListInline(SNode* head)
{
    SNode* curr = head;
    while (curr != nullptr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

// Добавление в начало
void pushFrontS(SNode*& head, int val)
{
    SNode* newNode = new SNode{ val, head };
    head = newNode;
}

// Добавление в конец
void pushBackS(SNode*& head, int val)
{
    SNode* newNode = new SNode{ val, nullptr };
    if (head == nullptr)
    {
        head = newNode;
        return;
    }
    SNode* curr = head;
    while (curr->next != nullptr)
    {
        curr = curr->next;
    }
    curr->next = newNode;
}

// Создание списка из arr
SNode* createSList(const int arr[], int n)
{
    SNode* head = nullptr;
    for (int i = 0; i < n; i++)
    {
        pushBackS(head, arr[i]);
    }
    return head;
}

// Добавление по заданному индексу
void insertAtS(SNode*& head, int index, int val)
{
    if (index <= 0 || head == nullptr)
    {
        pushFrontS(head, val);
        return;
    }
    SNode* curr = head;
    for (int i = 0; i < index - 1 && curr->next != nullptr; i++)
    {
        curr = curr->next;
    }
    SNode* newNode = new SNode{ val, curr->next };
    curr->next = newNode;
}

// Добавление перед элементом с заданным индексом
void insertBeforeS(SNode*& head, int index, int val)
{
    insertAtS(head, index, val);
}

// Добавление после элемента с заданным индексом
void insertAfterS(SNode*& head, int index, int val)
{
    if (head == nullptr || index < 0)
    {
        pushFrontS(head, val);
        return;
    }
    SNode* curr = head;
    for (int i = 0; i < index && curr->next != nullptr; i++)
    {
        curr = curr->next;
    }
    SNode* newNode = new SNode{ val, curr->next };
    curr->next = newNode;
}

// Удаление k элементов, начиная с заданного индекса
void deleteKS(SNode*& head, int index, int k)
{
    for (int count = 0; count < k && head != nullptr; count++)
    {
        if (index <= 0)
        {
            SNode* temp = head;
            head = head->next;
            delete temp;
        }
        else
        {
            SNode* curr = head;
            for (int i = 0; i < index - 1 && curr->next != nullptr; i++)
            {
                curr = curr->next;
            }
            if (curr->next != nullptr)
            {
                SNode* temp = curr->next;
                curr->next = temp->next;
                delete temp;
            }
        }
    }
}

// Добавление k элементов, начиная с заданного индекса
void insertKS(SNode*& head, int index, const int arr[], int k)
{
    for (int i = 0; i < k; i++)
    {
        insertAtS(head, index + i, arr[i]);
    }
}

// Пошаговая сортировка вставкой (однонаправленный список)
void insertionSortS(SNode*& head)
{
    SNode* sorted = nullptr;
    SNode* curr = head;
    int step = 1;

    cout << "\nПошаговая сортировка однонаправленного списка:" << endl;
    while (curr != nullptr)
    {
        SNode* next = curr->next;
        if (sorted == nullptr || sorted->data >= curr->data)
        {
            curr->next = sorted;
            sorted = curr;
        }
        else
        {
            SNode* s = sorted;
            while (s->next != nullptr && s->next->data < curr->data)
            {
                s = s->next;
            }
            curr->next = s->next;
            s->next = curr;
        }

        cout << "  Шаг " << step++ << ": отсортированная часть -> ";
        printSListInline(sorted);

        curr = next;
    }
    head = sorted;
}

// Удаление однонаправленного списка
void clearSList(SNode*& head)
{
    while (head != nullptr)
    {
        SNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// 2. ДВУНАПРАВЛЕННЫЙ СПИСОК
struct DNode
{
    int data;
    DNode* prev;
    DNode* next;
};

// Печать двунаправленного списка
void printDList(DNode* head)
{
    if (head == nullptr)
    {
        cout << "Список пустой" << endl;
        return;
    }
    DNode* curr = head;
    cout << "NULL <-> ";
    while (curr != nullptr)
    {
        cout << curr->data << " <-> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

// Вспомогательная печать элементов двунаправленного списка в строку (для шагов сортировки)
void printDListInline(DNode* head)
{
    DNode* curr = head;
    while (curr != nullptr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

// Добавление в начало
void pushFrontD(DNode*& head, DNode*& tail, int val)
{
    DNode* newNode = new DNode{ val, nullptr, head };
    if (head != nullptr)
    {
        head->prev = newNode;
    }
    else
    {
        tail = newNode;
    }
    head = newNode;
}

// Добавление в конец
void pushBackD(DNode*& head, DNode*& tail, int val)
{
    DNode* newNode = new DNode{ val, tail, nullptr };
    if (tail != nullptr)
    {
        tail->next = newNode;
    }
    else
    {
        head = newNode;
    }
    tail = newNode;
}

// Создание двунаправленного списка из arr
void createDList(DNode*& head, DNode*& tail, const int arr[], int n)
{
    head = tail = nullptr;
    for (int i = 0; i < n; i++)
    {
        pushBackD(head, tail, arr[i]);
    }
}

// Добавление по заданному индексу
void insertAtD(DNode*& head, DNode*& tail, int index, int val)
{
    if (index <= 0 || head == nullptr)
    {
        pushFrontD(head, tail, val);
        return;
    }
    DNode* curr = head;
    for (int i = 0; i < index - 1 && curr->next != nullptr; i++)
    {
        curr = curr->next;
    }
    if (curr->next == nullptr)
    {
        pushBackD(head, tail, val);
        return;
    }
    DNode* newNode = new DNode{ val, curr, curr->next };
    curr->next->prev = newNode;
    curr->next = newNode;
}

// Добавление перед элементом с заданным индексом
void insertBeforeD(DNode*& head, DNode*& tail, int index, int val)
{
    insertAtD(head, tail, index, val);
}

// Добавление после элемента с заданным индексом
void insertAfterD(DNode*& head, DNode*& tail, int index, int val)
{
    if (head == nullptr || index < 0)
    {
        pushFrontD(head, tail, val);
        return;
    }
    DNode* curr = head;
    for (int i = 0; i < index && curr->next != nullptr; i++)
    {
        curr = curr->next;
    }
    if (curr->next == nullptr)
    {
        pushBackD(head, tail, val);
        return;
    }
    DNode* newNode = new DNode{ val, curr, curr->next };
    curr->next->prev = newNode;
    curr->next = newNode;
}

// Удаление k элементов, начиная с заданного индекса
void deleteKD(DNode*& head, DNode*& tail, int index, int k)
{
    for (int count = 0; count < k && head != nullptr; count++)
    {
        DNode* curr = head;
        for (int i = 0; i < index && curr != nullptr; i++)
        {
            curr = curr->next;
        }
        if (curr == nullptr) break;

        if (curr->prev != nullptr)
        {
            curr->prev->next = curr->next;
        }
        else
        {
            head = curr->next;
        }

        if (curr->next != nullptr)
        {
            curr->next->prev = curr->prev;
        }
        else
        {
            tail = curr->prev;
        }
        delete curr;
    }
}

// Добавление k элементов, начиная с заданного индекса
void insertKD(DNode*& head, DNode*& tail, int index, const int arr[], int k)
{
    for (int i = 0; i < k; i++)
    {
        insertAtD(head, tail, index + i, arr[i]);
    }
}

// Пошаговая сортировка вставкой (двунаправленный список)
void insertionSortD(DNode*& head, DNode*& tail)
{
    DNode* sorted = nullptr;
    DNode* curr = head;
    int step = 1;

    cout << "\nПошаговая сортировка двунаправленного списка:" << endl;
    while (curr != nullptr)
    {
        DNode* next = curr->next;
        curr->prev = curr->next = nullptr;

        if (sorted == nullptr || sorted->data >= curr->data)
        {
            curr->next = sorted;
            if (sorted != nullptr) sorted->prev = curr;
            sorted = curr;
        }
        else
        {
            DNode* s = sorted;
            while (s->next != nullptr && s->next->data < curr->data)
            {
                s = s->next;
            }
            curr->next = s->next;
            if (s->next != nullptr) s->next->prev = curr;
            s->next = curr;
            curr->prev = s;
        }

        cout << "  Шаг " << step++ << ": отсортированная часть -> ";
        printDListInline(sorted);

        curr = next;
    }
    head = sorted;
    tail = head;
    while (tail != nullptr && tail->next != nullptr)
    {
        tail = tail->next;
    }
}

// Удаление двунаправленного списка
void clearDList(DNode*& head, DNode*& tail)
{
    while (head != nullptr)
    {
        DNode* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int initArr[] = { 40, 10, 50, 20, 30 };
    int addBatch[] = { 77, 88 }; // k = 2 элемента для пакетной вставки

    // Однонаправленный список
    cout << "=== 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    SNode* sHead = createSList(initArr, 5);
    cout << "Исходный список:                        ";
    printSList(sHead);

    pushFrontS(sHead, 5);
    cout << "После добавления 5 в начало:            ";
    printSList(sHead);

    pushBackS(sHead, 60);
    cout << "После добавления 60 в конец:            ";
    printSList(sHead);

    insertAtS(sHead, 3, 99);
    cout << "После вставки 99 по индексу 3:          ";
    printSList(sHead);

    insertBeforeS(sHead, 2, 11);
    cout << "После вставки 11 ПЕРЕД индексом 2:      ";
    printSList(sHead);

    insertAfterS(sHead, 2, 22);
    cout << "После вставки 22 ПОСЛЕ индексом 2:      ";
    printSList(sHead);

    deleteKS(sHead, 2, 3);
    cout << "После удаления k=3 эл. с индекса 2:     ";
    printSList(sHead);

    insertKS(sHead, 2, addBatch, 2);
    cout << "После вставки k=2 эл. (77, 88) с инд. 2:";
    printSList(sHead);

    insertionSortS(sHead);
    cout << "Отсортированный список:                 ";
    printSList(sHead);

    clearSList(sHead);
    cout << "\nПосле удаления списка:                  ";
    printSList(sHead);

    // Двунаправленный список
    cout << "\n=== 2. ДВУНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    DNode* dHead = nullptr;
    DNode* dTail = nullptr;
    createDList(dHead, dTail, initArr, 5);
    cout << "Исходный список:                        ";
    printDList(dHead);

    pushFrontD(dHead, dTail, 5);
    cout << "После добавления 5 в начало:            ";
    printDList(dHead);

    pushBackD(dHead, dTail, 60);
    cout << "После добавления 60 в конец:            ";
    printDList(dHead);

    insertAtD(dHead, dTail, 3, 99);
    cout << "После вставки 99 по индексу 3:          ";
    printDList(dHead);

    insertBeforeD(dHead, dTail, 2, 11);
    cout << "После вставки 11 ПЕРЕД индексом 2:      ";
    printDList(dHead);

    insertAfterD(dHead, dTail, 2, 22);
    cout << "После вставки 22 ПОСЛЕ индексом 2:      ";
    printDList(dHead);

    deleteKD(dHead, dTail, 2, 3);
    cout << "После удаления k=3 эл. с индекса 2:     ";
    printDList(dHead);

    insertKD(dHead, dTail, 2, addBatch, 2);
    cout << "После вставки k=2 эл. (77, 88) с инд. 2:";
    printDList(dHead);

    insertionSortD(dHead, dTail);
    cout << "Отсортированный список:                 ";
    printDList(dHead);

    clearDList(dHead, dTail);
    cout << "\nПосле удаления списка:                  ";
    printDList(dHead);

    return 0;
}