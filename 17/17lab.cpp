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
