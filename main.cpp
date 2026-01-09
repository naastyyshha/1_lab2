#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cassert>

using namespace std;

// Функция подсчитывает частоту каждого значения в массиве строк
// и заменяет каждое значение на его количество
// Время: O(n), Память: O(k) где k — количество строк
vector<int> stringCount(const vector<string> &arr) {
    // unordered_map для хранения частоты каждой строки, где ключ - строчка, значение - количество повторений
    // Размер одной записи около 64 байта
    // Общая память: O(k) * 64 байт
    unordered_map<string, int> count;

    // Подсчёт частот
    for (const string &s: arr) {
        // + 8 байт
        // если ключа нет, создаётся со значением 0, затем увеличивается
        // Операция O(1)
        count[s]++; // + 0 байт
    }

    // Вектор для результата
    vector<int> result; // + 24 байта (std::vector 24 байта)
    // + 4 байта на каждый элемент

    // Замена каждого элемента на его частоту
    for (const string &s: arr) {
        // + 8 байт
        // O(1)
        result.push_back(count[s]); // + 4 байта на элемент (добавляет int)
    }

    return result;
}

// Тесты
void tests() {
    assert((stringCount({"Orange", "Yellow", "Orange"}) == vector<int>{2, 1, 2}));

    assert((stringCount({"A", "B", "C", "A", "B"}) == vector<int>{2, 2, 1, 2, 2}));

    assert((stringCount({"X"}) == vector<int>{1}));

    assert((stringCount({"Hi", "Hi", "Hi"}) == vector<int>{3, 3, 3}));

    assert((stringCount({"a1", "b2", "a1", "9z"}) == vector<int>{2, 1, 2, 1}));
    // + 0 байт
    // assert не выделяет памяти, только сравнивает
    cout << "All tests passed" << endl;
}

int main() {
    // Тестим
    // 0 дополнительной памяти
    tests();

    // Открываем входной файл
    ifstream inputFile("input.txt"); // + 24 байта

    // Вектор для хранения всех строк из файла
    // Каждая строка 24 байта
    vector<string> inputLines;


    string line;

    // Читаем файл
    while (getline(inputFile, line)) {
        // + 0 байт
        inputLines.push_back(line); // + 24 байта, копирование строки в вектор
        // + длина строки байт
    }
    inputFile.close();

    vector<int> encoded = stringCount(inputLines);
    // + 24 байта (вектор сам по себе)
    // + 4 байта на каждый элемент (int)


    ofstream outputFile("output.txt"); // + 24 байта

    // Записываем результат
    for (int count: encoded) {
        // + 4 байта - int
        outputFile << count << '\n'; // + 0 байт
    }
    outputFile.close();

    cout << "All counts were written in 'output.txt' " << endl;

    return 0; // + 0 байт
}
