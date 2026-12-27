# Лабораторная работа №17. Мини-проект «Фильмы»

**Студент:** Ториев Сали, ПИЖ-б-о-25-1. **Вариант:** 13. **Язык:** C++

**Репозиторий:** https://github.com/TorievSali/AlgotimC-plus-plus

## Цель работы

Разработать консольную систему учёта фильмов с наследованием и полиморфизмом, сортировкой и поиском, сохранением данных в файл и обработкой исключений.

## Теория

Сериализация — преобразование объекта в форму для сохранения или передачи, десериализация — обратный процесс. В проекте используется текстовый файл: сначала количество фильмов, затем по шесть строк на фильм.

Исключение — событие, нарушающее обычный ход программы. Ошибка генерируется оператором throw в блоке try и обрабатывается в catch.

## Задание

Вариант 13 «Фильмы»: типы Боевик, Комедия, Драма; сортировка по рейтингу и длительности; поиск по названию, режиссёру и году.

## Диаграмма классов

```mermaid
classDiagram
  class Movie { <<abstract>> +type() +feature() +print() +save() }
  Movie <|-- Action
  Movie <|-- Comedy
  Movie <|-- Drama
  Library *-- Movie
```

## Код

```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// Базовый абстрактный класс
class Movie {
protected:
    string title, director;
    int year, duration;
    double rating;
public:
    Movie(const string& t, const string& d, int y, int m, double r)
        : title(t), director(d), year(y), duration(m), rating(r) {}
    virtual ~Movie() = default;

    virtual string type() const = 0;     // название жанра
    virtual string feature() const = 0;  // особенность жанра

    string getTitle() const { return title; }
    string getDirector() const { return director; }
    int getYear() const { return year; }
    int getDuration() const { return duration; }
    double getRating() const { return rating; }

    void print() const {
        cout << type() << ": " << title << ", " << director << ", " << year
             << ", " << duration << " мин, " << rating << " (" << feature() << ")" << endl;
    }

    // Сериализация: каждое поле с новой строки
    void save(ostream& out) const {
        out << type() << '\n' << title << '\n' << director << '\n'
            << year << '\n' << duration << '\n' << rating << '\n';
    }
};

// Производные классы
class Action : public Movie {
public:
    using Movie::Movie;
    string type() const override { return "Боевик"; }
    string feature() const override { return "много трюков"; }
};

class Comedy : public Movie {
public:
    using Movie::Movie;
    string type() const override { return "Комедия"; }
    string feature() const override { return "для отдыха"; }
};

class Drama : public Movie {
public:
    using Movie::Movie;
    string type() const override { return "Драма"; }
    string feature() const override { return "серьёзный сюжет"; }
};

// Преобразование строки в число с проверками
template <class T>
T toNumber(const string& s, T low, T high) {
    istringstream in(s);
    T value;
    char extra;
    if (!(in >> value) || in >> extra)
        throw invalid_argument("введено не число");
    if (value < low || value > high)
        throw out_of_range("число вне диапазона");
    return value;
}

struct InputClosed {}; // ввод закончился

string readLine(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) throw InputClosed();
        if (!s.empty()) return s;
    }
}

// Повторяет запрос, пока не введено правильное число
template <class T>
T readNumber(const string& prompt, T low, T high) {
    while (true) {
        try {
            return toNumber<T>(readLine(prompt), low, high);
        }
        catch (const invalid_argument& e) {
            cout << "Ошибка: " << e.what() << endl;
        }
        catch (const out_of_range& e) {
            cout << "Ошибка: " << e.what() << " (" << low << "-" << high << ")" << endl;
        }
    }
}

// unique_ptr сам освобождает память
unique_ptr<Movie> makeMovie(const string& type, const string& t, const string& d,
                            int y, int m, double r) {
    if (type == "Боевик") return make_unique<Action>(t, d, y, m, r);
    if (type == "Комедия") return make_unique<Comedy>(t, d, y, m, r);
    if (type == "Драма") return make_unique<Drama>(t, d, y, m, r);
    throw runtime_error("неизвестный тип фильма");
}

class Library {
    vector<unique_ptr<Movie>> movies;

    void checkNotEmpty() const {
        if (movies.empty()) throw logic_error("список пуст");
    }
public:
    void add(unique_ptr<Movie> m) { movies.push_back(move(m)); }

    void show() const {
        checkNotEmpty();
        for (size_t i = 0; i < movies.size(); i++) {
            cout << i + 1 << ". ";
            movies[i]->print();
        }
    }

    void remove(int number) {
        checkNotEmpty();
        if (number < 1 || number > (int)movies.size())
            throw out_of_range("фильма с таким номером нет");
        movies.erase(movies.begin() + number - 1);
    }

    void sortByRating() {
        checkNotEmpty();
        sort(movies.begin(), movies.end(), [](const auto& a, const auto& b) {
            return a->getRating() > b->getRating();
        });
        show();
    }

    void sortByDuration() {
        checkNotEmpty();
        sort(movies.begin(), movies.end(), [](const auto& a, const auto& b) {
            return a->getDuration() < b->getDuration();
        });
        show();
    }

    // Поиск по любому условию
    template <class Condition>
    void find(Condition condition) const {
        checkNotEmpty();
        bool found = false;
        for (const auto& m : movies)
            if (condition(*m)) {
                m->print();
                found = true;
            }
        if (!found) cout << "Не найдено" << endl;
    }

    void save(const string& name) const {
        ofstream out(name);
        if (!out) throw runtime_error("не удалось записать файл, укажите другое имя");
        out << movies.size() << '\n';
        for (const auto& m : movies) m->save(out);
        out.close();
        if (!out) throw runtime_error("ошибка записи, укажите другое имя");
    }

    void load(const string& name) {
        ifstream in(name);
        if (!in) throw runtime_error("не удалось открыть файл");

        auto next = [&in]() {
            string s;
            if (!getline(in, s)) throw runtime_error("файл повреждён");
            return s;
        };

        vector<unique_ptr<Movie>> loaded; // список меняется только при успехе
        try {
            int n = toNumber<int>(next(), 0, 100000);
            for (int i = 0; i < n; i++) {
                string type = next(), t = next(), d = next();
                int y = toNumber<int>(next(), 1895, 2026);
                int m = toNumber<int>(next(), 1, 1000);
                double r = toNumber<double>(next(), 0, 10);
                loaded.push_back(makeMovie(type, t, d, y, m, r));
            }
        }
        catch (const logic_error&) { // invalid_argument и out_of_range
            throw runtime_error("неверные данные в файле");
        }
        movies = move(loaded);
    }
};

void addMovie(Library& lib) {
    int kind = readNumber<int>("Тип (1-боевик, 2-комедия, 3-драма): ", 1, 3);
    const string types[] = { "Боевик", "Комедия", "Драма" };
    string t = readLine("Название: ");
    string d = readLine("Режиссёр: ");
    int y = readNumber<int>("Год: ", 1895, 2026);
    int m = readNumber<int>("Длительность: ", 1, 1000);
    double r = readNumber<double>("Рейтинг: ", 0, 10);
    lib.add(makeMovie(types[kind - 1], t, d, y, m, r));
}

int main() {
    setlocale(LC_ALL, "ru");
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    Library lib;
    cout << "1-добавить 2-показать 3-удалить 4-по рейтингу 5-по длительности" << endl
         << "6-название 7-режиссёр 8-год 9-сохранить 10-загрузить 0-выход" << endl;
    try {
        while (true) {
            int choice = readNumber<int>("> ", 0, 10);
            if (choice == 0) break;
            try {
                switch (choice) {
                case 1: addMovie(lib); break;
                case 2: lib.show(); break;
                case 3: lib.remove(readNumber<int>("Номер: ", -1000000, 1000000)); break;
                case 4: lib.sortByRating(); break;
                case 5: lib.sortByDuration(); break;
                case 6: {
                    string s = readLine("Название: ");
                    lib.find([&](const Movie& m) { return m.getTitle().find(s) != string::npos; });
                    break;
                }
                case 7: {
                    string s = readLine("Режиссёр: ");
                    lib.find([&](const Movie& m) { return m.getDirector().find(s) != string::npos; });
                    break;
                }
                case 8: {
                    int y = readNumber<int>("Год: ", 1895, 2026);
                    lib.find([&](const Movie& m) { return m.getYear() == y; });
                    break;
                }
                case 9: lib.save(readLine("Файл: ")); cout << "Сохранено" << endl; break;
                case 10: lib.load(readLine("Файл: ")); cout << "Загружено" << endl; break;
                }
            }
            catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
    }
    catch (const InputClosed&) {
        cout << endl;
    }
    return 0;
}
```

## Результат

```text
1-добавить 2-показать 3-удалить 4-по рейтингу 5-по длительности
6-название 7-режиссёр 8-год 9-сохранить 10-загрузить 0-выход
> 1
Тип (1-боевик, 2-комедия, 3-драма): 1
Название: Матрица
Режиссёр: Вачовски
Год: 1999
Длительность: 136
Рейтинг: 8.7
> 1
Тип (1-боевик, 2-комедия, 3-драма): 2
Название: Маска
Режиссёр: Рассел
Год: 1994
Длительность: 101
Рейтинг: 8.0
> 1
Тип (1-боевик, 2-комедия, 3-драма): 3
Название: Побег из Шоушенка
Режиссёр: Дарабонт
Год: 1994
Длительность: 142
Рейтинг: 9.3
> 4
1. Драма: Побег из Шоушенка, Дарабонт, 1994, 142 мин, 9.3 (серьёзный сюжет)
2. Боевик: Матрица, Вачовски, 1999, 136 мин, 8.7 (много трюков)
3. Комедия: Маска, Рассел, 1994, 101 мин, 8 (для отдыха)
> 5
1. Комедия: Маска, Рассел, 1994, 101 мин, 8 (для отдыха)
2. Боевик: Матрица, Вачовски, 1999, 136 мин, 8.7 (много трюков)
3. Драма: Побег из Шоушенка, Дарабонт, 1994, 142 мин, 9.3 (серьёзный сюжет)
> 6
Название: Мат
Боевик: Матрица, Вачовски, 1999, 136 мин, 8.7 (много трюков)
> 7
Режиссёр: Рассел
Комедия: Маска, Рассел, 1994, 101 мин, 8 (для отдыха)
> 8
Год: 1994
Комедия: Маска, Рассел, 1994, 101 мин, 8 (для отдыха)
Драма: Побег из Шоушенка, Дарабонт, 1994, 142 мин, 9.3 (серьёзный сюжет)
> 9
Файл: movies.txt
Сохранено
> 0
```

```text
1-добавить 2-показать 3-удалить 4-по рейтингу 5-по длительности
6-название 7-режиссёр 8-год 9-сохранить 10-загрузить 0-выход
> 2
Ошибка: список пуст
> abc
Ошибка: введено не число
> 15
Ошибка: число вне диапазона (0-10)
> 10
Файл: нет.txt
Ошибка: не удалось открыть файл
> 10
Файл: movies.txt
Загружено
> 3
Номер: 7
Ошибка: фильма с таким номером нет
> 3
Номер: 1
> 2
1. Боевик: Матрица, Вачовски, 1999, 136 мин, 8.7 (много трюков)
2. Драма: Побег из Шоушенка, Дарабонт, 1994, 142 мин, 9.3 (серьёзный сюжет)
> 9
Файл: /нет/movies.txt
Ошибка: не удалось записать файл, укажите другое имя
> 0
```

## Использование исключений

| Ситуация | Исключение | Что происходит |
|---|---|---|
| Файл не открывается или повреждён | runtime_error | сообщение, работа продолжается |
| Ошибка записи в файл | runtime_error | предлагается другое имя |
| Введено не число | invalid_argument | повтор запроса |
| Число вне диапазона | out_of_range | повтор запроса |
| Удаление несуществующего фильма | out_of_range | сообщение |
| Действие с пустым списком | logic_error | сообщение |

## Контрольные вопросы

**1. Что такое сериализация и для чего нужна?**

Сохранение состояния объектов, чтобы данные не терялись после завершения программы и их можно было передать.

**2. Какие способы сериализации есть в C++?**

Текстовая, бинарная и с помощью библиотек.

**3. Плюсы и минусы текстовой сериализации?**

Файл читается человеком и переносим, но занимает больше места и требует разбора.

**4. Плюсы и минусы бинарной сериализации?**

Компактная и быстрая, но не читается и зависит от платформы; объекты с указателями и string нельзя записывать как есть.

**5. Что такое исключение и зачем механизм исключений?**

Сигнал об ошибке; позволяет отделить обработку ошибок от основного кода.

**6. Какие конструкции используются?**

try — проверяемый блок, throw — генерация, catch — обработка.

**7. Разница catch (const std::exception& e) и catch (...)?**

Первый ловит стандартные исключения и даёт сообщение what(), второй ловит всё, но без информации.

**8. Какие стандартные классы исключений есть?**

exception, runtime_error, logic_error, invalid_argument, out_of_range, bad_alloc.

**9. Как создать свой класс исключения?**

Унаследовать от std::exception или std::runtime_error.

**10. Почему деструкторы не должны бросать исключения?**

Исключение из деструктора обычно приводит к std::terminate.

**11. Как обрабатывать ошибки ввода?**

Читать строку, преобразовывать, при ошибке бросать исключение и повторять запрос.

**12. Как обрабатывать ошибки файлов?**

Проверять состояние потока и бросать runtime_error.

**13. Что такое RAII?**

Ресурс принадлежит объекту и освобождается в деструкторе, в том числе при исключении, как в unique_ptr и ofstream.

**14. Как обрабатывать bad_alloc?**

Перехватить catch (const std::bad_alloc&) или общий catch по std::exception и сообщить о нехватке памяти.

**15. Где в проекте используются исключения?**

При вводе чисел, удалении, работе с пустым списком и файлами.

## Выводы

Создана система учёта фильмов: абстрактный класс и три производных, хранение в vector, две сортировки, три вида поиска, сохранение и загрузка из текстового файла. Все ошибочные ситуации обрабатываются исключениями, память освобождается автоматически благодаря unique_ptr.
