# Лабораторная работа №4. Односвязный и двусвязный списки

**Студент:** Ториев Сали Алиевич

**Группа:** ПИЖ-б-о-25-1

**Вариант:** 13 (средний уровень) — Метод sort() для двусвязного списка

**Технология:** C++

**Репозиторий:** https://github.com/TorievSali/AlgotimC-plus-plus

---

## 1. Цель работы

Научиться реализовывать шаблонные классы односвязного и двусвязного списков. Освоить операции вставки, удаления, поиска, обхода и сортировки элементов. Научиться правильно управлять динамической памятью и оценивать сложность операций.

---

## 2. Теоретическое обоснование

**Связный список** — структура данных, элементы (узлы) которой не лежат в памяти непрерывно. Узел хранит данные и указатели на соседние узлы.

**head** — указатель на первый узел, **tail** — на последний. В пустом списке оба равны `nullptr`.

| Операция | Динамический массив | Односвязный список | Двусвязный список |
|---|---|---|---|
| Доступ по индексу | O(1) | O(n) | O(n) |
| Вставка в начало | O(n) | O(1) | O(1) |
| Вставка в конец | O(1) амортиз. | O(1) с tail | O(1) с tail |
| Удаление из начала | O(n) | O(1) | O(1) |
| Удаление из конца | O(1) | O(n) | O(1) |
| Поиск по значению | O(n) | O(n) | O(n) |

---

## 3. Постановка задачи (Вариант 13, средний уровень)

Реализовать шаблонный класс двусвязного списка с базовыми операциями и дополнительной функциональностью.

- **Двусвязный список:** метод `sort()` — сортировка пузырьком или вставками
- **Базовая часть:** односвязный список с методами `push_front`, `find`, `insert_after` (вставить элемент после заданного)

---

## 4. Листинг программы (`lab4.cpp`)

```cpp
#include <iostream>
#include <stdexcept>
using namespace std;

// Односвязный список (базовая часть): push_front, find, insert_after
template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int count;

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~SinglyLinkedList() { clear(); }

    // Копирование запрещено, чтобы не удалить одни и те же узлы дважды
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    // Вставка в начало, O(1)
    void push_front(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        if (tail == nullptr) tail = newNode;
        count++;
    }

    // Поиск по значению, O(n). Если элемента нет, возвращает nullptr
    Node* find(const T& value) const {
        Node* current = head;
        while (current != nullptr && current->data != value)
            current = current->next;
        return current;
    }

    // Вставка value после первого элемента, равного target, O(n)
    bool insert_after(const T& target, const T& value) {
        Node* node = find(target);
        if (node == nullptr) return false;
        Node* newNode = new Node(value);
        newNode->next = node->next;
        node->next = newNode;
        if (node == tail) tail = newNode;
        count++;
        return true;
    }

    // Вывод списка, O(n)
    void print() const {
        cout << "[";
        for (Node* c = head; c != nullptr; c = c->next) {
            cout << c->data;
            if (c->next != nullptr) cout << ", ";
        }
        cout << "]" << endl;
    }

    // Удаление всех узлов, O(n)
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        count = 0;
    }

    int size() const { return count; }
};

// Двусвязный список с сортировкой (средний уровень)
template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int count;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~DoublyLinkedList() { clear(); }

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // Вставка в начало, O(1)
    void push_front(const T& value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        count++;
    }

    // Вставка в конец, O(1)
    void push_back(const T& value) {
        Node* newNode = new Node(value);
        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    // Удаление из начала, O(1)
    void pop_front() {
        if (head == nullptr) throw underflow_error("Список пуст");
        Node* temp = head;
        head = head->next;
        if (head != nullptr) head->prev = nullptr;
        else tail = nullptr;
        delete temp;
        count--;
    }

    // Удаление из конца, O(1)
    void pop_back() {
        if (tail == nullptr) throw underflow_error("Список пуст");
        Node* temp = tail;
        tail = tail->prev;
        if (tail != nullptr) tail->next = nullptr;
        else head = nullptr;
        delete temp;
        count--;
    }

    // Сортировка пузырьком по возрастанию: O(n^2), для готового списка O(n)
    void sort() {
        if (head == nullptr) return;       // пустой список
        Node* last = nullptr;              // хвост после last готов
        bool swapped = true;
        while (swapped) {
            swapped = false;
            Node* current = head;
            while (current->next != last) {
                if (current->data > current->next->data) {
                    // меняем местами данные соседних узлов
                    T temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                }
                current = current->next;
            }
            last = current;
        }
    }

    // Вывод в прямом порядке, O(n)
    void print() const {
        cout << "[";
        for (Node* c = head; c != nullptr; c = c->next) {
            cout << c->data;
            if (c->next != nullptr) cout << ", ";
        }
        cout << "]" << endl;
    }

    // Вывод в обратном порядке, O(n)
    void printReverse() const {
        cout << "[";
        for (Node* c = tail; c != nullptr; c = c->prev) {
            cout << c->data;
            if (c->prev != nullptr) cout << ", ";
        }
        cout << "]" << endl;
    }

    // Удаление всех узлов, O(n)
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        count = 0;
    }

    int size() const { return count; }
};

int main() {
    setlocale(LC_ALL, "ru");

    cout << "=== Односвязный список ===" << endl;
    SinglyLinkedList<int> s;
    s.push_front(30);
    s.push_front(20);
    s.push_front(10);
    cout << "Список: ";
    s.print();
    cout << "Поиск 20: " << (s.find(20) ? "найден" : "не найден") << endl;
    s.insert_after(20, 25);
    cout << "После вставки 25 после 20: ";
    s.print();
    if (!s.insert_after(99, 1))
        cout << "Элемента 99 нет, вставка не выполнена" << endl;
    cout << "Размер: " << s.size() << endl;

    cout << "\n=== Двусвязный список ===" << endl;
    DoublyLinkedList<int> d;
    d.push_back(42);
    d.push_back(7);
    d.push_back(19);
    d.push_back(3);
    d.push_front(25);
    cout << "Исходный список: ";
    d.print();
    d.sort();
    cout << "После sort(): ";
    d.print();
    cout << "Обратный порядок: ";
    d.printReverse();
    d.pop_front();
    d.pop_back();
    cout << "После pop_front и pop_back: ";
    d.print();
    cout << "Размер: " << d.size() << endl;

    d.clear();
    d.sort();
    try {
        d.pop_back();
    } catch (const underflow_error& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    return 0;
}
```

### Анализ сложности операций

| Класс | Операция | Сложность | Обоснование |
|---|---|---|---|
| Оба | `push_front` | O(1) | Меняется только начало списка |
| Оба | `print`, `clear` | O(n) | Проход по всем узлам |
| Оба | `size` | O(1) | Возврат поля count |
| Односвязный | `find` | O(n) | Последовательный поиск от head |
| Односвязный | `insert_after` | O(n) | Поиск O(n), сама вставка O(1) |
| Двусвязный | `push_back` | O(1) | Есть указатель tail |
| Двусвязный | `pop_front`, `pop_back` | O(1) | Соседний узел известен сразу |
| Двусвязный | `printReverse` | O(n) | Проход от tail по prev |
| Двусвязный | `sort` | O(n²), лучший случай O(n) | Пузырьковая сортировка с флагом обменов |

---

## 5. Результаты работы

![Вывод программы](screenshots/skrin1.png)

Рисунок 1 — Вывод программы

---

## 6. Ответы на контрольные вопросы

**1. Чем связный список отличается от динамического массива?**

Узлы списка расположены в памяти произвольно и связаны указателями, а элементы массива лежат подряд. В списке нет доступа по индексу за O(1), зато вставка и удаление не требуют сдвига элементов.

**2. Какие операции в односвязном списке выполняются за O(1)?**

Вставка в начало, удаление из начала, вставка в конец при наличии tail, вставка после уже найденного узла.

**3. Почему удаление из конца односвязного списка требует O(n) времени?**

Нужно найти предпоследний узел, а указателя назад нет, поэтому список проходится от head.

**4. Какие преимущества даёт хранение указателя tail в односвязном списке?**

tail позволяет добавлять элемент в конец за O(1) без прохода по всему списку.

**5. Чем двусвязный список отличается от односвязного?**

У узла двусвязного списка есть два указателя (prev и next), и список можно обходить в обе стороны.

**6. Какие операции в двусвязном списке выполняются быстрее, чем в односвязном?**

Удаление из конца и удаление узла по указателю на него: O(1) вместо O(n).

**7. Что такое «голова» (head) и «хвост» (tail) списка?**

head — первый узел списка, tail — последний.

**8. Как удалить узел из середины односвязного списка?**

Найти предыдущий узел, записать в его next адрес узла, следующего за удаляемым, и освободить память удаляемого. Если удаляется последний узел, нужно перенести tail на предыдущий.

**9. Как удалить узел из середины двусвязного списка? Почему это проще?**

Связать соседей: node->prev->next = node->next и node->next->prev = node->prev, затем delete node. Проще, потому что предыдущий узел не нужно искать.

**10. Что произойдёт, если забыть обновить tail при удалении?**

tail будет указывать на освобождённую память (висячий указатель), и следующее обращение к нему приведёт к неопределённому поведению.

**11. Как реализовать реверс односвязного списка?**

Пройти по списку с тремя указателями (предыдущий, текущий, следующий), разворачивая next у каждого узла, затем поменять местами head и tail.

**12. Как обнаружить цикл в связном списке?**

Алгоритмом Флойда: два указателя движутся со скоростью один и два узла за шаг. Если они встретились, цикл есть.

**13. В каких случаях стоит использовать список вместо массива?**

Когда часто вставляют и удаляют элементы в начале или по известной позиции, а доступ по индексу не нужен.

**14. Какая дополнительная память требуется для каждого узла списка?**

Один указатель в односвязном списке и два в двусвязном (по 8 байт на 64-разрядной системе), не считая служебных данных аллокатора.

**15. Почему доступ по индексу в списке имеет сложность O(n)?**

Чтобы добраться до i-го элемента, нужно последовательно пройти по указателям все предыдущие.

---

## 7. Вывод

Реализованы шаблонные классы односвязного и двусвязного списков. В двусвязный список добавлен метод `sort()`, сортирующий элементы пузырьком путём обмена данными соседних узлов. Двусвязный список удаляет элементы с конца за O(1), но требует дополнительной памяти на указатель `prev`. Память освобождается в деструкторах, удаление из пустого списка обрабатывается исключениями.

---

## 8. Список использованных источников

- Документация C++ (cppreference): https://en.cppreference.com/
- Big-O Cheat Sheet: https://www.bigocheatsheet.com/
- Шаблоны C++: https://metanit.com/cpp/tutorial/6.1.php
