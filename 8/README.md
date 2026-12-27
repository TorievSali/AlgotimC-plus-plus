# Лабораторная работа №8. Двоичный поиск. Хеш-таблицы

**Студент:** Ториев Сали Алиевич

**Группа:** ПИЖ-б-о-25-1

**Вариант:** 13

**Технология:** C++

**Репозиторий:** https://github.com/TorievSali/AlgotimC-plus-plus

---

## 1. Цель работы

Реализовать двоичный поиск и хеш-таблицу с методом цепочек, сравнить производительность поиска.

## 2. Теоретическое обоснование

Двоичный поиск работает только с отсортированным массивом: на каждом шаге интервал поиска делится пополам.

std::lower_bound двоичным поиском находит первый элемент, не меньший заданного. Затем нужно проверить, равен ли он искомому.

Хеш-таблица вычисляет по ключу индекс ячейки. Коллизия возникает, когда разные ключи получают один индекс; в методе цепочек такие элементы хранятся в связном списке.

Коэффициент загрузки — отношение числа элементов к числу ячеек. Когда он превышает 0,75, таблица расширяется и элементы распределяются заново.

## 3. Постановка задачи (Вариант 13)

- Двоичный поиск (вариант 13): тип int, поиск с помощью std::lower_bound.
- Хеш-таблица (вариант 13): метод цепочек с динамическим расширением, ключ и значение типа int.
- Сравнительный анализ для N = 1000, 10000, 100000, включая итеративный двоичный поиск.

## 4. Листинг программы (`lab8.cpp`)

```cpp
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
```

### Анализ сложности

| Операция | Средний случай | Худший случай | Память |
|---|---|---|---|
| lower_bound | O(log n) | O(log n) | O(1) |
| Двоичный поиск | O(log n) | O(log n) | O(1) |
| Вставка в таблицу | O(1) амортизированно | O(n) | O(1), при расширении O(n) |
| Поиск в таблице | O(1) | O(n) | O(1) |
| Удаление | O(1) | O(n) | O(1) |

## 5. Результаты работы

![Вывод программы](screenshots/skrin1.png)

Рисунок 1 — Вывод программы

### Сравнительная таблица производительности

| N | lower_bound, мкс | Двоичный, мкс | Хеш-таблица, мкс |
|---|---|---|---|
| 1000 | 11833 | 10244 | 645 |
| 10000 | 15239 | 12900 | 652 |
| 100000 | 19475 | 16602 | 3022 |

## 6. Ответы на контрольные вопросы

**1. Какое условие необходимо для применения двоичного поиска?**

Массив должен быть отсортирован.

**2. Какова сложность двоичного поиска? Почему она логарифмическая?**

O(log n): на каждом шаге интервал уменьшается вдвое.

**3. В чём разница между итеративной и рекурсивной реализацией двоичного поиска?**

Итеративная использует цикл и O(1) памяти, рекурсивная — стек вызовов O(log n).

**4. Чем опасен вариант mid = (left + right) / 2? Как правильно вычислять середину?**

Сумма может переполнить int. Правильно: left + (right - left) / 2.

**5. Что такое хеш-таблица? Из каких компонентов она состоит?**

Структура для хранения пар ключ-значение: массив ячеек, хеш-функция и способ разрешения коллизий.

**6. Какие требования предъявляются к хеш-функции?**

Одинаковый результат для одного ключа, равномерное распределение и быстрое вычисление.

**7. Что такое коллизия в хеш-таблице? Как с ней бороться?**

Совпадение индексов у разных ключей. Применяют метод цепочек или открытую адресацию.

**8. В чём отличие метода цепочек от открытой адресации?**

В цепочках элементы одной ячейки лежат в списке, при открытой адресации ищется другая свободная ячейка массива.

**9. Что такое первичная и вторичная кластеризация?**

Первичная — сплошные занятые участки при линейном пробировании. Вторичная — ключи с одним начальным индексом проходят одинаковую последовательность ячеек.

**10. Какова средняя и худшая сложность операций в хеш-таблице?**

В среднем O(1), в худшем O(n).

**11. Когда эффективнее использовать двоичный поиск, а когда - хеш-таблицу?**

Хеш-таблица — для частого поиска по точному ключу. Двоичный поиск — когда данные уже отсортированы, нужен порядок или поиск по диапазону.

**12. Что такое коэффициент загрузки хеш-таблицы? Почему он важен?**

Число элементов, делённое на число ячеек. Чем он больше, тем длиннее цепочки.

**13. Как работает рехеширование (динамическое расширение хеш-таблицы)?**

Создаётся массив большего размера, для каждого элемента вычисляется новый индекс.

**14. Как выбрать размер хеш-таблицы? Почему часто выбирают простое число?**

С учётом ожидаемого числа элементов. Простой размер уменьшает совпадения при взятии остатка для ключей с общим шагом.

**15. Как реализовать хеш-функцию для строк?**

Полиномиально: h = (h * 31 + c) % size для каждого символа c.

## 7. Вывод

Реализованы поиск через std::lower_bound, итеративный двоичный поиск и хеш-таблица с цепочками и динамическим расширением. При N = 100000 серия из 100000 поисков заняла: lower_bound — 19475 мкс, двоичный поиск — 16602 мкс, хеш-таблица — 3022 мкс. При N = 1000 значения были 11833, 10244 и 645 мкс. Это результат одного замера.

## 8. Список использованных источников

- Документация C++ (cppreference): https://en.cppreference.com/
