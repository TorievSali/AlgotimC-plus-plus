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
