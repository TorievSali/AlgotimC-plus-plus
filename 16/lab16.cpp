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
