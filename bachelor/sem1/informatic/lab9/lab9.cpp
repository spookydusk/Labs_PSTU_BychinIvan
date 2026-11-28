#include <iostream>
#include <fstream>
#include <string>
#include <clocale>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    ofstream outF1("F1.txt");
    if (!outF1.is_open()) {
        cout << "Ошибка при создании файла F1.txt!" << endl;
        return 1;
    }

    string initialLines[10] = {
        "Алгоритм сортировки работает за квадратичное время.",
        "Сегодня на первой паре сдавали лабораторную работу.",
        "Автобус утром снова опоздал на десять минут.",
        "В библиотеке выдали учебник по программированию.",
        "Анализ данных помогает найти ошибки в программе.",
        "На следующей неделе начинается зачетная сессия.",
        "Антон забыл флешку с исходным кодом дома.",
        "Компилятор выдал предупреждение на пятой строке.",
        "Архив с проектом нужно отправить преподавателю.",
        "Вечером планирую доделать отчет по практике."
    };

    for (int i = 0; i < 10; i++) {
        outF1 << initialLines[i] << '\n';
    }
    outF1.close();

    ifstream inF1("F1.txt");
    ofstream outF2("F2.txt");
    if (!inF1.is_open() || !outF2.is_open()) {
        cout << "Ошибка открытия файлов для копирования!" << endl;
        return 1;
    }

    string line;
    cout << "Содержимое файла F1.txt:\n";
    cout << "--------------------------------------------------\n";
    while (getline(inF1, line)) {
        cout << line << '\n';
        if (!line.empty() && (line[0] == 'А' || line[0] == 'A')) {
            outF2 << line << '\n';
        }
    }
    cout << "--------------------------------------------------\n\n";

    inF1.close();
    outF2.close();

    ifstream inF2("F2.txt");
    if (!inF2.is_open()) {
        cout << "Ошибка открытия файла F2.txt для чтения!" << endl;
        return 1;
    }

    cout << "Содержимое файла F2.txt (строки на букву 'А'):\n";
    cout << "--------------------------------------------------\n";
    while (getline(inF2, line)) {
        cout << line << '\n';
    }
    cout << "--------------------------------------------------\n\n";
    inF2.close();

    inF2.open("F2.txt");
    int wordCount = 0;
    string word;
    while (inF2 >> word) {
        wordCount++;
    }
    inF2.close();

    cout << "Количество слов в файле F2.txt: " << wordCount << endl;

    return 0;
}