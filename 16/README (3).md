# Лабораторная работа №16. Иерархия классов. Наследование и полиморфизм

**Студент:** Ториев Сали Алиевич

**Группа:** ПИЖ-б-о-25-1

**Вариант:** 13 (средний уровень)

**Технология:** C++

**Репозиторий:** https://github.com/TorievSali/AlgotimC-plus-plus

---

## 1. Цель работы

Освоить наследование и полиморфизм, реализовать алгоритмы сортировки по паттерну «Стратегия» с фабрикой объектов и клонированием.

## 2. Теоретическое обоснование

Наследование позволяет создать новый класс на основе существующего. Открытое наследование выражает отношение «является».

Виртуальный метод переопределяется в наследнике и при вызове через указатель на базовый класс выбирается по типу объекта. Класс с чисто виртуальным методом называется абстрактным.

Паттерн «Стратегия» помещает алгоритмы в отдельные классы с общим интерфейсом, поэтому их можно менять во время работы программы.

## 3. Постановка задачи (Вариант 13)

- Средний уровень, вариант 13: алгоритмы сортировки, реализация разных алгоритмов (паттерн «Стратегия»).
- Требования: абстрактный базовый класс, виртуальные методы, статический счётчик объектов, метод clone(), фабрика объектов.

## 4. Листинг программы (`lab16.cpp`)

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
using namespace std;

// Абстрактный базовый класс - стратегия сортировки
class SortStrategy {
    static int count;                                // количество живых объектов

public:
    SortStrategy() { count++; }
    SortStrategy(const SortStrategy&) { count++; }
    virtual ~SortStrategy() { count--; }

    virtual void sort(vector<int>& data) const = 0;  // чисто виртуальные методы
    virtual string name() const = 0;
    virtual unique_ptr<SortStrategy> clone() const = 0;

    static int getCount() { return count; }
};
int SortStrategy::count = 0;

class BubbleSort : public SortStrategy {
public:
    void sort(vector<int>& data) const override {
        for (size_t i = 0; i + 1 < data.size(); i++)
            for (size_t j = 0; j + 1 < data.size() - i; j++)
                if (data[j] > data[j + 1]) swap(data[j], data[j + 1]);
    }
    string name() const override { return "Пузырьковая"; }
    unique_ptr<SortStrategy> clone() const override { return make_unique<BubbleSort>(*this); }
};

class InsertionSort : public SortStrategy {
public:
    void sort(vector<int>& data) const override {
        for (size_t i = 1; i < data.size(); i++) {
            int key = data[i];
            size_t j = i;
            while (j > 0 && data[j - 1] > key) {
                data[j] = data[j - 1];
                j--;
            }
            data[j] = key;
        }
    }
    string name() const override { return "Вставками"; }
    unique_ptr<SortStrategy> clone() const override { return make_unique<InsertionSort>(*this); }
};

class QuickSort : public SortStrategy {
    static void quick(vector<int>& a, int low, int high) {
        if (low >= high) return;
        int pivot = a[low + (high - low) / 2];
        int i = low, j = high;
        while (i <= j) {
            while (a[i] < pivot) i++;
            while (a[j] > pivot) j--;
            if (i <= j) swap(a[i++], a[j--]);
        }
        quick(a, low, j);
        quick(a, i, high);
    }

public:
    void sort(vector<int>& data) const override { quick(data, 0, (int)data.size() - 1); }
    string name() const override { return "Быстрая"; }
    unique_ptr<SortStrategy> clone() const override { return make_unique<QuickSort>(*this); }
};

// Фабрика объектов. Для неизвестного типа возвращает nullptr
unique_ptr<SortStrategy> createStrategy(const string& type) {
    if (type == "bubble") return make_unique<BubbleSort>();
    if (type == "insertion") return make_unique<InsertionSort>();
    if (type == "quick") return make_unique<QuickSort>();
    return nullptr;
}

// Контекст: использует любую стратегию через базовый класс
class Sorter {
    unique_ptr<SortStrategy> strategy;

public:
    void setStrategy(unique_ptr<SortStrategy> s) { strategy = move(s); }

    void sort(vector<int>& data) const {
        if (!strategy) {
            cout << "Стратегия не выбрана" << endl;
            return;
        }
        strategy->sort(data);                        // позднее связывание
        cout << strategy->name() << ": ";
        for (int x : data) cout << x << " ";
        cout << endl;
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    const vector<int> source = {64, 34, 25, 12, 22, 11, 90, 5};
    cout << "Исходный массив: ";
    for (int x : source) cout << x << " ";
    cout << endl;

    Sorter sorter;
    for (string type : {"bubble", "insertion", "quick"}) {
        vector<int> data = source;
        sorter.setStrategy(createStrategy(type));
        sorter.sort(data);
    }
    cout << "Объектов стратегий: " << SortStrategy::getCount() << endl;

    {
        auto original = createStrategy("quick");
        auto copy = original->clone();
        cout << "\nКлон стратегии: " << copy->name() << endl;
        cout << "Объектов после клонирования: " << SortStrategy::getCount() << endl;
    }
    cout << "После выхода из блока: " << SortStrategy::getCount() << endl;

    if (!createStrategy("shell")) cout << "\nТип shell неизвестен фабрике" << endl;
}
```

## 5. Результаты работы

![Вывод программы](screenshots/skrin1.png)

Вывод программы

## 6. Ответы на контрольные вопросы

**1. Что такое наследование? Какие виды наследования есть в C++?**

Создание класса на основе другого. Виды: public, protected, private.

**2. Что такое открытое (public) наследование? Какое отношение оно реализует?**

Открытые члены базового класса остаются открытыми, защищённые — защищёнными. Это отношение «является».

**3. Что такое виртуальный метод? Для чего он нужен?**

Метод, который можно переопределить так, чтобы вызов выбирался по настоящему типу объекта.

**4. Что такое чисто виртуальный метод и абстрактный класс?**

Метод с записью = 0. Класс с таким методом абстрактный, его объект создать нельзя.

**5. Почему деструктор базового класса должен быть виртуальным?**

Иначе удаление наследника через указатель на базовый класс даст неопределённое поведение.

**6. Что такое позднее связывание (динамический полиморфизм)?**

Выбор метода во время выполнения программы.

**7. Как переопределить метод в производном классе? Что такое override?**

Объявить метод с той же сигнатурой. override просит компилятор проверить, что он действительно переопределяет виртуальный.

**8. Что такое RTTI? Как работает dynamic_cast?**

Информация о типе во время выполнения. dynamic_cast проверяет тип: для указателя при неудаче возвращает nullptr, для ссылки бросает исключение.

**9. Как вызвать метод базового класса из производного?**

Указать имя класса: Base::method().

**10. Что такое диаграмма классов UML? Какие основные элементы?**

Схема классов с их полями, методами и связями: наследование, композиция, агрегация, зависимость.

**11. Что такое паттерн «Стратегия»? Где он применяется?**

Набор взаимозаменяемых алгоритмов с общим интерфейсом: сортировка, сжатие, шифрование.

**12. Что такое виртуальный деструктор? Почему он важен?**

Деструктор с virtual: при удалении через базовый указатель вызываются деструкторы наследника и базового класса.

## 7. Вывод

Реализованы три стратегии сортировки с общим абстрактным базовым классом, фабрика объектов, клонирование и статический счётчик. Контекст Sorter работает с любой стратегией через интерфейс базового класса, поэтому для нового алгоритма достаточно добавить класс и строку в фабрике.

## 8. Список использованных источников

- Документация C++ (cppreference): https://en.cppreference.com/
