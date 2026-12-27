#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <algorithm>
using namespace std;

// Префикс-функция
vector<int> prefixFunction(const string& s) {
    vector<int> pi(s.size(), 0);
    for (size_t i = 1; i < s.size(); i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// КМП: для каждой позиции текста - сколько символов образца совпало
vector<int> kmp(const string& text, const string& pattern) {
    vector<int> pi = prefixFunction(pattern);
    vector<int> match(text.size(), 0);
    int m = pattern.size();
    int j = 0;
    for (size_t i = 0; i < text.size(); i++) {
        while (j > 0 && (j == m || text[i] != pattern[j])) j = pi[j - 1];
        if (text[i] == pattern[j]) j++;
        match[i] = j;
    }
    return match;
}

// Чтение списка чисел из строки
list<int> readList() {
    string line;
    getline(cin, line);
    istringstream in(line);
    list<int> result;
    int x;
    while (in >> x) result.push_back(x);
    return result;
}

int main() {
    setlocale(LC_ALL, "ru");

    string text, pattern;
    cout << "Текст: ";
    getline(cin, text);
    cout << "Образец: ";
    getline(cin, pattern);
    if (text.empty() || pattern.empty()) {
        cout << "Пустая строка" << endl;
        return 1;
    }

    cout << "Префикс-функция: ";
    for (int x : prefixFunction(pattern)) cout << x << " ";
    cout << endl;

    // все вхождения
    vector<int> match = kmp(text, pattern);
    cout << "Позиции: ";
    bool found = false;
    for (size_t i = 0; i < match.size(); i++) {
        if (match[i] == (int)pattern.size()) {
            cout << i + 1 - pattern.size() << " ";
            found = true;
        }
    }
    if (!found) cout << "нет";
    cout << endl;

    // Вариант 13: наибольшее совпадение с суффиксом образца.
    // Суффикс превращается в префикс, если перевернуть обе строки
    string rText(text.rbegin(), text.rend());
    string rPattern(pattern.rbegin(), pattern.rend());
    vector<int> rMatch = kmp(rText, rPattern);
    // ищем с конца, чтобы получить первое вхождение в исходном тексте
    auto best = max_element(rMatch.rbegin(), rMatch.rend());
    int len = *best;
    if (len > 0) {
        int pos = text.size() - (rMatch.rend() - best);
        cout << "Суффикс: " << pattern.substr(pattern.size() - len)
             << ", длина " << len << ", позиция " << pos << endl;
    }
    else {
        cout << "Суффикс не найден" << endl;
    }

    // STL, вариант 13: объединение двух отсортированных списков
    cout << "Список 1: ";
    list<int> a = readList();
    cout << "Список 2: ";
    list<int> b = readList();
    a.sort(); // merge работает только с отсортированными списками
    b.sort();
    a.merge(b);
    cout << "Результат: ";
    for (int x : a) cout << x << " ";
    cout << endl;

    return 0;
}
