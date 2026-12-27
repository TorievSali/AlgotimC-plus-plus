#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
using namespace std;

// Шаблонный динамический массив - упрощённый аналог std::vector
template <typename T>
class Vector {
private:
    T* data; // динамический массив в куче
    int sz;  // сколько элементов хранится
    int cap; // на сколько элементов выделена память

public:
    // Конструктор по умолчанию: пустой вектор, память не выделяется
    Vector() : data(nullptr), sz(0), cap(0) {}

    // Конструктор с размером: n элементов со значением по умолчанию
    explicit Vector(int n) : data(nullptr), sz(0), cap(0) {
        if (n < 0) throw invalid_argument("Размер не может быть отрицательным");
        data = new T[n](); // () - элементы инициализируются значением T()
        sz = cap = n;
    }

    // Правило пяти

    // 1. Деструктор: освобождает память
    ~Vector() {
        delete[] data;
    }

    // 2. Конструктор копирования: глубокая копия
    Vector(const Vector& other) : data(new T[other.cap]()), sz(other.sz), cap(other.cap) {
        for (int i = 0; i < sz; i++) data[i] = other.data[i];
    }

    // 3. Оператор присваивания копированием (copy-and-swap)
    Vector& operator=(const Vector& other) {
        if (this != &other) { // защита от самоприсваивания
            Vector temp(other);
            swap(temp);
        }
        return *this;
    }

    // 4. Конструктор перемещения: забираем память у другого объекта
    Vector(Vector&& other) noexcept : data(other.data), sz(other.sz), cap(other.cap) {
        other.data = nullptr;
        other.sz = 0;
        other.cap = 0;
    }

    // 5. Оператор присваивания перемещением
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) { // защита от самоприсваивания
            delete[] data;
            data = other.data;
            sz = other.sz;
            cap = other.cap;
            other.data = nullptr;
            other.sz = 0;
            other.cap = 0;
        }
        return *this;
    }

    // Обмен содержимым двух векторов
    void swap(Vector& other) noexcept {
        std::swap(data, other.data);
        std::swap(sz, other.sz);
        std::swap(cap, other.cap);
    }

    // Доступ по индексу с проверкой выхода за границы
    T& operator[](int index) {
        if (index < 0 || index >= sz) throw out_of_range("Индекс вне диапазона");
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= sz) throw out_of_range("Индекс вне диапазона");
        return data[index];
    }

    int size() const { return sz; }
    int capacity() const { return cap; }
    bool empty() const { return sz == 0; }

    // Итераторы (обычные указатели) - нужны для range-based for
    T* begin() { return data; }
    T* end() { return data + sz; }
    const T* begin() const { return data; }
    const T* end() const { return data + sz; }

    // Увеличение ёмкости без изменения размера
    void reserve(int newCap) {
        if (newCap <= cap) return;
        T* newData = new T[newCap]();
        for (int i = 0; i < sz; i++) newData[i] = data[i];
        delete[] data;
        data = newData;
        cap = newCap;
    }

    // Добавление в конец: при переполнении ёмкость удваивается
    void push_back(const T& value) {
        T x = value; // копия на случай v.push_back(v[0])
        if (sz == cap) reserve(cap == 0 ? 1 : cap * 2);
        data[sz++] = x;
    }

    // Удаление последнего элемента
    void pop_back() {
        if (empty()) throw underflow_error("Вектор пуст");
        sz--;
    }

    // Изменение размера: новые элементы получают значение value
    void resize(int newSize, const T& value = T()) {
        if (newSize < 0) throw invalid_argument("Размер не может быть отрицательным");
        T x = value;
        reserve(newSize);
        for (int i = sz; i < newSize; i++) data[i] = x;
        sz = newSize;
    }

    // Вариант 13: сортировка пузырьком

    // По возрастанию; если за проход не было обменов, массив уже отсортирован
    void sort() {
        for (int i = 0; i < sz - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < sz - i - 1; j++) {
                if (data[j + 1] < data[j]) {
                    std::swap(data[j], data[j + 1]);
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }

    // Вывод содержимого
    void print() const {
        cout << "[";
        for (int i = 0; i < sz; i++) {
            if (i > 0) cout << ", ";
            cout << data[i];
        }
        cout << "]" << endl;
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    Vector<int> v;
    for (int x : { 42, 7, 19, 3, 25 }) v.push_back(x);
    cout << "Вектор: ";
    v.print();
    cout << "Размер: " << v.size() << ", ёмкость: " << v.capacity() << endl;

    v.pop_back();
    cout << "После pop_back: ";
    v.print();

    v.resize(6, 1);
    cout << "После resize(6, 1): ";
    v.print();

    Vector<int> sized(3);
    cout << "Вектор из 3 элементов: ";
    sized.print();

    // копирование
    Vector<int> a(v);
    a[0] = 100;
    cout << "Копия: ";
    a.print();
    cout << "Оригинал: ";
    v.print();

    Vector<int> b;
    b = v;
    cout << "Присваивание: ";
    b.print();

    // перемещение
    Vector<int> c(std::move(a));
    cout << "Перемещение: ";
    c.print();
    cout << "Размер источника: " << a.size() << endl;

    Vector<int> d;
    d = std::move(c);
    cout << "Перемещающее присваивание: ";
    d.print();

    v.sort();
    cout << "После сортировки: ";
    v.print();

    Vector<string> s;
    s.push_back("pear");
    s.push_back("apple");
    s.push_back("cherry");
    s.sort();
    cout << "Строки после сортировки: ";
    s.print();

    // проверка выхода за границы
    try {
        cout << v[100] << endl;
    }
    catch (const out_of_range& e) {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}
