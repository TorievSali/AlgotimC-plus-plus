# Лабораторная работа №5. Стек, очередь, дек, приоритетная очередь

**Студент:** Ториев Сали Алиевич

**Группа:** ПИЖ-б-о-25-1

**Вариант:** 13

**Технология:** C++

**Репозиторий:** https://github.com/TorievSali/AlgotimC-plus-plus

---

## 1. Цель работы

Научиться реализовывать стек, очередь, дек и приоритетную очередь, освоить принципы LIFO и FIFO, реализацию приоритетной очереди на куче и оценку сложности операций.

## 2. Теоретическое обоснование

Стек работает по принципу LIFO: последним добавили, первым забрали.

Очередь работает по принципу FIFO: первым добавили, первым забрали.

Дек позволяет добавлять и удалять элементы с обоих концов.

В приоритетной очереди первым извлекается элемент с наибольшим приоритетом. Обычно она строится на двоичной куче, где родитель не меньше своих потомков.

## 3. Постановка задачи (Вариант 13)

- Стек: поддержка операции reverse() (разворот).
- Очередь: операция rotate(k) (циклический сдвиг).
- Дек: операция removeAt(index).
- Приоритетная очередь: восстановить свойство кучи (heapify) для произвольного массива.

## 4. Листинг программы (`lab5.cpp`)

```cpp
#include <iostream>
#include <stdexcept>
using namespace std;

// Стек на динамическом массиве (LIFO)
class Stack {
    int capacity = 4;
    int count = 0;
    int* data = new int[capacity];

public:
    ~Stack() { delete[] data; }

    void push(int value) {
        if (count == capacity) {             // массив заполнен, увеличиваем
            capacity *= 2;
            int* temp = new int[capacity];
            for (int i = 0; i < count; i++) temp[i] = data[i];
            delete[] data;
            data = temp;
        }
        data[count++] = value;
    }

    int pop() {
        if (isEmpty()) throw underflow_error("Стек пуст");
        return data[--count];
    }

    int top() const {
        if (isEmpty()) throw underflow_error("Стек пуст");
        return data[count - 1];
    }

    // Разворот стека: меняем местами элементы с двух концов
    void reverse() {
        for (int i = 0; i < count / 2; i++)
            swap(data[i], data[count - 1 - i]);
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    void print() const {
        for (int i = 0; i < count; i++) cout << data[i] << " ";
        cout << endl;
    }
};

// Очередь на кольцевом буфере (FIFO)
class Queue {
    int capacity = 4;
    int first = 0;
    int count = 0;
    int* data = new int[capacity];

public:
    ~Queue() { delete[] data; }

    void enqueue(int value) {
        if (count == capacity) {             // буфер заполнен, увеличиваем
            int* temp = new int[capacity * 2];
            for (int i = 0; i < count; i++) temp[i] = data[(first + i) % capacity];
            delete[] data;
            data = temp;
            first = 0;
            capacity *= 2;
        }
        data[(first + count) % capacity] = value;
        count++;
    }

    int dequeue() {
        if (isEmpty()) throw underflow_error("Очередь пуста");
        int value = data[first];
        first = (first + 1) % capacity;
        count--;
        return value;
    }

    int front() const {
        if (isEmpty()) throw underflow_error("Очередь пуста");
        return data[first];
    }

    // Циклический сдвиг: k раз переносим первый элемент в конец
    void rotate(int k) {
        if (isEmpty()) return;
        k %= count;
        if (k < 0) k += count;               // отрицательное k - сдвиг вправо
        for (int i = 0; i < k; i++) enqueue(dequeue());
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    void print() const {
        for (int i = 0; i < count; i++) cout << data[(first + i) % capacity] << " ";
        cout << endl;
    }
};

// Дек на двусвязном списке
class Deque {
    struct Node {
        int data;
        Node* prev;
        Node* next;
    };
    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;

public:
    ~Deque() {
        while (!isEmpty()) pop_front();
    }

    void push_front(int value) {
        Node* node = new Node{value, nullptr, head};
        if (head) head->prev = node;
        else tail = node;
        head = node;
        count++;
    }

    void push_back(int value) {
        Node* node = new Node{value, tail, nullptr};
        if (tail) tail->next = node;
        else head = node;
        tail = node;
        count++;
    }

    int pop_front() {
        if (isEmpty()) throw underflow_error("Дек пуст");
        return removeAt(0);
    }

    int pop_back() {
        if (isEmpty()) throw underflow_error("Дек пуст");
        return removeAt(count - 1);
    }

    int front() const {
        if (isEmpty()) throw underflow_error("Дек пуст");
        return head->data;
    }

    int back() const {
        if (isEmpty()) throw underflow_error("Дек пуст");
        return tail->data;
    }

    // Удаление элемента по индексу (нумерация с 0)
    int removeAt(int index) {
        if (index < 0 || index >= count) throw out_of_range("Неверный индекс");
        Node* node = head;
        if (index == count - 1) node = tail;
        else for (int i = 0; i < index; i++) node = node->next;

        if (node->prev) node->prev->next = node->next;
        else head = node->next;
        if (node->next) node->next->prev = node->prev;
        else tail = node->prev;

        int value = node->data;
        delete node;
        count--;
        return value;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    void print() const {
        for (Node* n = head; n; n = n->next) cout << n->data << " ";
        cout << endl;
    }
};

// Приоритетная очередь на max-heap
class PriorityQueue {
    int capacity = 4;
    int count = 0;
    int* heap = new int[capacity];

    void resize(int newCapacity) {
        int* temp = new int[newCapacity];
        for (int i = 0; i < count; i++) temp[i] = heap[i];
        delete[] heap;
        heap = temp;
        capacity = newCapacity;
    }

    void heapifyUp(int i) {
        while (i > 0 && heap[i] > heap[(i - 1) / 2]) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    void heapifyDown(int i) {
        while (2 * i + 1 < count) {
            int child = 2 * i + 1;           // левый потомок
            if (child + 1 < count && heap[child + 1] > heap[child]) child++;
            if (heap[i] >= heap[child]) break;
            swap(heap[i], heap[child]);
            i = child;
        }
    }

public:
    ~PriorityQueue() { delete[] heap; }

    void push(int value) {
        if (count == capacity) resize(capacity * 2);
        heap[count] = value;
        heapifyUp(count++);
    }

    int pop() {
        if (isEmpty()) throw underflow_error("Приоритетная очередь пуста");
        int value = heap[0];
        heap[0] = heap[--count];
        heapifyDown(0);
        return value;
    }

    int top() const {
        if (isEmpty()) throw underflow_error("Приоритетная очередь пуста");
        return heap[0];
    }

    // Восстановление свойства кучи для произвольного массива, O(n)
    void heapify(const int* arr, int n) {
        count = 0;
        if (n > capacity) resize(n);
        for (int i = 0; i < n; i++) heap[i] = arr[i];
        count = n;
        for (int i = count / 2 - 1; i >= 0; i--) heapifyDown(i);
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }

    void print() const {
        for (int i = 0; i < count; i++) cout << heap[i] << " ";
        cout << endl;
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    Stack s;
    for (int i = 1; i <= 5; i++) s.push(i);
    cout << "Стек: ";
    s.print();
    s.reverse();
    cout << "После reverse: ";
    s.print();
    cout << "pop: " << s.pop() << ", top: " << s.top() << endl;

    Queue q;
    for (int i = 1; i <= 5; i++) q.enqueue(i * 10);
    cout << "\nОчередь: ";
    q.print();
    q.rotate(2);
    cout << "После rotate(2): ";
    q.print();
    cout << "dequeue: " << q.dequeue() << ", front: " << q.front() << endl;

    Deque d;
    d.push_back(2);
    d.push_back(3);
    d.push_back(4);
    d.push_front(1);
    cout << "\nДек: ";
    d.print();
    d.removeAt(2);
    cout << "После removeAt(2): ";
    d.print();
    d.pop_front();
    d.pop_back();
    cout << "После pop_front и pop_back: ";
    d.print();

    PriorityQueue pq;
    int arr[] = {3, 9, 2, 7, 5, 11};
    pq.heapify(arr, 6);
    cout << "\nКуча после heapify: ";
    pq.print();
    pq.push(10);
    cout << "Извлечение по приоритету: ";
    while (!pq.isEmpty()) cout << pq.pop() << " ";
    cout << endl;

    // Проверка обработки ошибок
    cout << endl;
    try { Stack e; e.pop(); }
    catch (const exception& ex) { cout << ex.what() << endl; }
    try { Queue e; e.dequeue(); }
    catch (const exception& ex) { cout << ex.what() << endl; }
    try { Deque e; e.pop_back(); }
    catch (const exception& ex) { cout << ex.what() << endl; }
    try { PriorityQueue e; e.pop(); }
    catch (const exception& ex) { cout << ex.what() << endl; }
    try { d.removeAt(10); }
    catch (const exception& ex) { cout << ex.what() << endl; }
}
```

### Анализ сложности операций

| Структура | Операция | Сложность |
|---|---|---|
| Стек | push | O(1) амортизированно |
| Стек | pop, top, isEmpty, size | O(1) |
| Стек | reverse | O(n) |
| Очередь | enqueue | O(1) амортизированно |
| Очередь | dequeue, front, isEmpty, size | O(1) |
| Очередь | rotate | O(k mod n), до O(n) |
| Дек | push, pop, front, back, isEmpty, size | O(1) |
| Дек | removeAt | O(n) |
| Куча | push, pop | O(log n) |
| Куча | top, isEmpty, size | O(1) |
| Куча | heapify | O(n) |

## 5. Результаты работы

![Вывод программы](screenshots/skrin1.png)

Рисунок 1 — Вывод программы

## 6. Ответы на контрольные вопросы

**1. В чём заключается принцип работы стека (LIFO)?**

Элемент, добавленный последним, извлекается первым.

**2. В чём заключается принцип работы очереди (FIFO)?**

Элемент, добавленный первым, извлекается первым.

**3. Чем дек отличается от обычной очереди?**

В деке можно добавлять и удалять с обоих концов, в очереди добавляют в конец, а удаляют из начала.

**4. Что такое приоритетная очередь? Где она применяется?**

Очередь, из которой первым выходит элемент с наибольшим приоритетом. Применяется в планировщиках задач и в алгоритме Дейкстры.

**5. Как реализовать стек на основе динамического массива?**

Хранить массив и число элементов, вершина находится в конце. Когда место кончается, массив увеличивается.

**6. Как реализовать очередь на основе кольцевого буфера?**

Хранить индекс первого элемента и количество, позиции считать по остатку от деления на размер массива.

**7. Почему приоритетную очередь обычно реализуют на куче?**

Куча даёт вставку и удаление за O(log n), а максимум за O(1).

**8. Какова сложность операций push и pop в стеке?**

O(1), для push амортизированно.

**9. Какова сложность операций enqueue и dequeue в очереди?**

O(1), для enqueue амортизированно.

**10. Какова сложность операций в приоритетной очереди? Почему?**

push и pop за O(log n), так как элемент проходит не больше высоты дерева. top за O(1).

**11. Как проверить правильность расстановки скобок с помощью стека?**

Открывающие скобки класть в стек, для каждой закрывающей снимать верхнюю и сверять. В конце стек должен быть пуст.

**12. Как реализовать очередь на двух стеках? Какова сложность?**

Добавлять в первый стек, извлекать из второго. Если второй пуст, перенести в него все элементы первого. Амортизированно O(1).

**13. Как реализовать дек на основе двусвязного списка?**

Хранить head и tail, вставлять и удалять узлы на обоих концах, обновляя prev и next.

**14. Как реализовать дек на основе кольцевого буфера?**

Хранить индекс начала и количество, при добавлении в начало сдвигать индекс назад по кругу.

**15. Как реализовать стек с поддержкой получения минимума за O(1)?**

Вести второй стек, на вершине которого лежит текущий минимум.

## 7. Вывод

Реализованы стек, очередь, дек и приоритетная очередь без использования контейнеров STL. Выполнены задания варианта 13: reverse(), rotate(k), removeAt(index) и heapify. Обращение к пустой структуре и неверный индекс обрабатываются исключениями.

## 8. Список использованных источников

- Документация C++ (cppreference): https://en.cppreference.com/
