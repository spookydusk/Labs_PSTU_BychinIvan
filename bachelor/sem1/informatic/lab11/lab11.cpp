#include <iostream>
#include <fstream>
#include <clocale>

using namespace std;

struct Node
{
    int key;
    Node* next;
};

// Создание однонаправленного списка из n элементов
Node* createList(int n)
{
    if (n <= 0) return nullptr;

    Node* first = nullptr;
    Node* last = nullptr;

    for (int i = 1; i <= n; i++)
    {
        Node* newNode = new Node;
        cout << "Введите значение " << i << "-го элемента: ";
        cin >> newNode->key;
        newNode->next = nullptr;

        if (first == nullptr)
        {
            first = newNode;
            last = newNode;
        }
        else
        {
            last->next = newNode;
            last = newNode;
        }
    }
    return first;
}

// Печать списка
void printList(Node* first)
{
    if (first == nullptr)
    {
        cout << "Список пустой" << endl;
        return;
    }

    Node* current = first;
    while (current != nullptr)
    {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}

// Удаление элемента с заданным ключом
Node* deleteByKey(Node* first, int targetKey)
{
    if (first == nullptr)
        return nullptr;

    if (first->key == targetKey)
    {
        Node* temp = first;
        first = first->next;
        delete temp;
        return first;
    }

    Node* current = first;
    while (current->next != nullptr && current->next->key != targetKey)
    {
        current = current->next;
    }

    if (current->next != nullptr)
    {
        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
    }
    else
    {
        cout << "Элемент с ключом " << targetKey << " не найден." << endl;
    }

    return first;
}

// Добавление нового элемента перед элементом с заданным ключом
Node* insertBeforeKey(Node* first, int targetKey, int newKey) {
    if (first == nullptr)
    {
        cout << "Список пустой, вставка невозможна." << endl;
        return nullptr;
    }

    // если вставляем перед самым первым элементом
    if (first->key == targetKey)
    {
        Node* newNode = new Node;
        newNode->key = newKey;
        newNode->next = first;
        return newNode;
    }

    Node* current = first;
    while (current->next != nullptr && current->next->key != targetKey)
    {
        current = current->next;
    }

    if (current->next != nullptr)
    {
        Node* newNode = new Node;
        newNode->key = newKey;
        newNode->next = current->next;
        current->next = newNode;
    }
    else
    {
        cout << "Элемент с ключом " << targetKey << " не найден." << endl;
    }

    return first;
}

// Запись списка в файл
void saveListToFile(Node* first, const string& filename)
{
    ofstream out(filename);
    if (!out.is_open())
    {
        cout << "Ошибка открытия файла для записи!" << endl;
        return;
    }

    Node* current = first;
    while (current != nullptr)
    {
        out << current->key << " ";
        current = current->next;
    }
    out.close();
}

// Удаление списка
Node* deleteList(Node* first)
{
    while (first != nullptr)
    {
        Node* temp = first;
        first = first->next;
        delete temp;
    }
    return nullptr;
}

// Восстановление списка из файла
Node* loadListFromFile(const string& filename)
{
    ifstream in(filename);
    if (!in.is_open())
    {
        cout << "Ошибка открытия файла для чтения!" << endl;
        return nullptr;
    }

    Node* first = nullptr;
    Node* last = nullptr;
    int val;

    while (in >> val)
    {
        Node* newNode = new Node;
        newNode->key = val;
        newNode->next = nullptr;

        if (first == nullptr)
        {
            first = newNode;
            last = newNode;
        }
        else
        {
            last->next = newNode;
            last = newNode;
        }
    }
    in.close();
    return first;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите количество элементов списка: ";
    cin >> n;

    Node* head = createList(n);
    cout << "\nИсходный список: ";
    printList(head);

    int delKey;
    cout << "\nВведите ключ элемента для удаления: ";
    cin >> delKey;
    head = deleteByKey(head, delKey);
    cout << "Список после удаления: ";
    printList(head);

    int targetKey, newKey;
    cout << "\nВведите ключ элемента, перед которым нужно вставить новый: ";
    cin >> targetKey;
    cout << "Введите значение нового элемента: ";
    cin >> newKey;
    head = insertBeforeKey(head, targetKey, newKey);
    cout << "Список после добавления: ";
    printList(head);

    saveListToFile(head, "list_data.txt");
    cout << "\nСписок записан в файл list_data.txt." << endl;

    head = deleteList(head);
    cout << "Список уничтожен. Проверка печати: ";
    printList(head);

    head = loadListFromFile("list_data.txt");
    cout << "\nВосстановленный из файла список: ";
    printList(head);

    head = deleteList(head);
    cout << "Окончательное уничтожение списка: ";
    printList(head);

    return 0;
}