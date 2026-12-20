#include <iostream>
#include <clocale>

using namespace std;

// Структура узла стека
struct StackNode
{
    int data;
    StackNode* next;
};

// Проверка стека на пустоту
bool isEmpty(StackNode* top)
{
    return top == nullptr;
}

// Печать стека (от вершины к дну)
void printStack(StackNode* top)
{
    if (isEmpty(top))
    {
        cout << "Стек пустой" << endl;
        return;
    }
    cout << "[Вершина] ";
    StackNode* curr = top;
    while (curr != nullptr)
    {
        cout << curr->data << " -> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

// Вспомогательная печать элементов стека в строку (для шагов сортировки)
void printStackInline(StackNode* top)
{
    StackNode* curr = top;
    while (curr != nullptr)
    {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << endl;
}

// Добавление элемента на вершину стека (Push)
void push(StackNode*& top, int val)
{
    StackNode* newNode = new StackNode{ val, top };
    top = newNode;
}

// Извлечение элемента с вершины стека (Pop)
int pop(StackNode*& top)
{
    if (isEmpty(top)) return -1;
    StackNode* temp = top;
    int val = temp->data;
    top = top->next;
    delete temp;
    return val;
}

// Добавление элемента в конец (на дно) стека
void pushBackStack(StackNode*& top, int val)
{
    StackNode* tempStack = nullptr;
    while (!isEmpty(top))
    {
        push(tempStack, pop(top));
    }
    push(top, val);
    while (!isEmpty(tempStack))
    {
        push(top, pop(tempStack));
    }
}

// Создание стека из массива (первый элемент массива окажется на дне, последний — на вершине)
StackNode* createStack(const int arr[], int n)
{
    StackNode* top = nullptr;
    for (int i = 0; i < n; i++)
    {
        push(top, arr[i]);
    }
    return top;
}

// Добавление элемента по заданному индексу от вершины (0 — на вершину)
void insertAtStack(StackNode*& top, int index, int val)
{
    StackNode* tempStack = nullptr;
    for (int i = 0; i < index && !isEmpty(top); i++)
    {
        push(tempStack, pop(top));
    }
    push(top, val);
    while (!isEmpty(tempStack))
    {
        push(top, pop(tempStack));
    }
}

// Добавление ПЕРЕД элементом с заданным индексом
void insertBeforeStack(StackNode*& top, int index, int val)
{
    insertAtStack(top, index, val);
}

// Добавление ПОСЛЕ элемента с заданным индексом
void insertAfterStack(StackNode*& top, int index, int val)
{
    if (isEmpty(top) || index < 0)
    {
        push(top, val);
        return;
    }
    insertAtStack(top, index + 1, val);
}

// Удаление k элементов, начиная с заданного индекса от вершины
void deleteKStack(StackNode*& top, int index, int k)
{
    StackNode* tempStack = nullptr;
    for (int i = 0; i < index && !isEmpty(top); i++)
    {
        push(tempStack, pop(top));
    }
    for (int count = 0; count < k && !isEmpty(top); count++)
    {
        pop(top);
    }
    while (!isEmpty(tempStack))
    {
        push(top, pop(tempStack));
    }
}

// Добавление k элементов, начиная с заданного индекса от вершины
void insertKStack(StackNode*& top, int index, const int arr[], int k)
{
    for (int i = 0; i < k; i++)
    {
        insertAtStack(top, index + i, arr[i]);
    }
}

// Пошаговая сортировка стека методом вставки
void insertionSortStack(StackNode*& top)
{
    StackNode* sortedStack = nullptr;
    int step = 1;

    cout << "\nПошаговая сортировка стека (LIFO):" << endl;
    while (!isEmpty(top))
    {
        int curr = pop(top);
        // Перекладываем из отсортированного стека элементы, которые меньше текущего
        while (sortedStack != nullptr && sortedStack->data < curr)
        {
            push(top, pop(sortedStack));
        }
        push(sortedStack, curr);

        cout << "  Шаг " << step++ << ": отсортированная часть -> ";
        printStackInline(sortedStack);
    }

    // Переворачиваем, чтобы наименьший элемент оказался на вершине
    while (!isEmpty(sortedStack))
    {
        push(top, pop(sortedStack));
    }
}

// Полная очистка стека
void clearStack(StackNode*& top)
{
    while (!isEmpty(top))
    {
        pop(top);
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");

    int initArr[] = { 30, 20, 50, 10, 40 }; // На вершине окажется 40
    int addBatch[] = { 77, 88 };            // k = 2 элемента для вставки

    cout << "=== РАБОТА СО СТЕКОМ (LIFO) ===" << endl;
    StackNode* top = createStack(initArr, 5);
    cout << "Исходный стек:                          ";
    printStack(top);

    push(top, 5);
    cout << "После добавления 5 на вершину (push):   ";
    printStack(top);

    pushBackStack(top, 60);
    cout << "После добавления 60 в конец (на дно):     ";
    printStack(top);

    int popped = pop(top);
    cout << "После снятия с вершины (pop = " << popped << "):       ";
    printStack(top);

    insertAtStack(top, 2, 99);
    cout << "После вставки 99 по индексу 2:          ";
    printStack(top);

    insertBeforeStack(top, 2, 11);
    cout << "После вставки 11 ПЕРЕД индексом 2:      ";
    printStack(top);

    insertAfterStack(top, 2, 22);
    cout << "После вставки 22 ПОСЛЕ индекса 2:       ";
    printStack(top);

    deleteKStack(top, 2, 3);
    cout << "После удаления k=3 эл. с индекса 2:     ";
    printStack(top);

    insertKStack(top, 2, addBatch, 2);
    cout << "После вставки k=2 эл. (77, 88) с инд. 2:";
    printStack(top);

    insertionSortStack(top);
    cout << "Отсортированный стек:                   ";
    printStack(top);

    clearStack(top);
    cout << "\nПосле очистки стека:                    ";
    printStack(top);

    return 0;
}