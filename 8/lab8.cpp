#include <iostream>
#include <algorithm>
#include <chrono>
#include <cstdlib>
using namespace std;
using namespace chrono;

// Двоичный поиск через std::lower_bound (вариант 13). -1, если элемента нет
int searchLowerBound(const int a[], int n, int target) {
    const int* p = lower_bound(a, a + n, target);   // первый элемент >= target
    if (p != a + n && *p == target) return p - a;
    return -1;
}

// Двоичный поиск, итеративная реализация
int binarySearch(const int a[], int n, int target) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (a[mid] == target) return mid;
        if (a[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// Хеш-таблица: метод цепочек с динамическим расширением
class HashTable {
    struct Node {
        int key;
        int value;
        Node* next;
    };
    int capacity = 11;
    int count = 0;
    Node** table = new Node*[capacity]();

    int hash(int key) const {                        // мультипликативный хеш
        return (static_cast<unsigned>(key) * 2654435761u) % capacity;
    }

    // Увеличение таблицы и перенос узлов по новым индексам
    void rehash() {
        int oldCapacity = capacity;
        Node** oldTable = table;
        capacity = capacity * 2 + 1;
        table = new Node*[capacity]();
        for (int i = 0; i < oldCapacity; i++) {
            Node* node = oldTable[i];
            while (node) {
                Node* next = node->next;
                int index = hash(node->key);
                node->next = table[index];
                table[index] = node;
                node = next;
            }
        }
        delete[] oldTable;
    }

public:
    ~HashTable() {
        for (int i = 0; i < capacity; i++)
            while (table[i]) {
                Node* next = table[i]->next;
                delete table[i];
                table[i] = next;
            }
        delete[] table;
    }

    // Указатель на значение или nullptr, если ключа нет
    int* find(int key) const {
        for (Node* node = table[hash(key)]; node; node = node->next)
            if (node->key == key) return &node->value;
        return nullptr;
    }

    void insert(int key, int value) {
        if (int* old = find(key)) {                  // ключ есть - обновляем
            *old = value;
            return;
        }
        if (count + 1 > capacity * 0.75) rehash();   // коэффициент загрузки
        int index = hash(key);
        table[index] = new Node{key, value, table[index]};
        count++;
    }

    bool remove(int key) {
        Node** link = &table[hash(key)];
        while (*link && (*link)->key != key) link = &(*link)->next;
        if (!*link) return false;
        Node* node = *link;
        *link = node->next;
        delete node;
        count--;
        return true;
    }

    int size() const { return count; }
    int buckets() const { return capacity; }
};

int main() {
    setlocale(LC_ALL, "ru");

    int a[] = {1, 3, 5, 7, 9, 11, 13};
    cout << "Массив: ";
    for (int x : a) cout << x << " ";
    cout << endl;
    for (int target : {1, 7, 13, 8}) {
        int index = searchLowerBound(a, 7, target);
        cout << "Поиск " << target << ": ";
        if (index == -1) cout << "не найден" << endl;
        else cout << "индекс " << index << endl;
    }
    cout << "Пустой массив: " << searchLowerBound(a, 0, 5) << endl;

    HashTable ht;
    for (int i = 1; i <= 20; i++) ht.insert(i, i * 10);
    cout << "\nЭлементов: " << ht.size() << ", ячеек: " << ht.buckets() << endl;
    cout << "Значение по ключу 7: " << *ht.find(7) << endl;
    ht.remove(7);
    cout << "После удаления ключ 7 " << (ht.find(7) ? "найден" : "не найден") << endl;
    cout << "Повторное удаление: " << (ht.remove(7) ? "выполнено" : "ключа нет") << endl;

    const int Q = 100000;                            // количество запросов
    cout << "\nВремя " << Q << " поисков (мкс)" << endl;
    cout << "N\tlower_bound\tДвоичный\tХеш-таблица" << endl;

    for (int n : {1000, 10000, 100000}) {
        int* arr = new int[n];
        int* queries = new int[Q];
        HashTable table;
        for (int i = 0; i < n; i++) {
            arr[i] = i * 2;                          // отсортированные числа
            table.insert(arr[i], i);
        }
        for (int i = 0; i < Q; i++) queries[i] = arr[rand() % n];

        int found1 = 0, found2 = 0, found3 = 0;
        auto t0 = high_resolution_clock::now();
        for (int i = 0; i < Q; i++) found1 += searchLowerBound(arr, n, queries[i]) != -1;
        auto t1 = high_resolution_clock::now();
        for (int i = 0; i < Q; i++) found2 += binarySearch(arr, n, queries[i]) != -1;
        auto t2 = high_resolution_clock::now();
        for (int i = 0; i < Q; i++) found3 += table.find(queries[i]) != nullptr;
        auto t3 = high_resolution_clock::now();

        cout << n << "\t" << duration_cast<microseconds>(t1 - t0).count()
             << "\t\t" << duration_cast<microseconds>(t2 - t1).count()
             << "\t\t" << duration_cast<microseconds>(t3 - t2).count() << endl;
        if (found1 != Q || found2 != Q || found3 != Q) cout << "Ошибка поиска" << endl;

        delete[] arr;
        delete[] queries;
    }
}
