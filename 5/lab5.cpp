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
