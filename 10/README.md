# Лабораторная работа №10. AVL-дерево. Префиксное дерево (Trie)

**Студент:** Ториев Сали

**Группа:** ПИЖ-б-о-25-1

**Вариант:** 13

**Технология:** C++

**Репозиторий:** https://github.com/TorievSali/AlgotimC-plus-plus

## 1. Цель работы

Реализовать самобалансирующееся AVL-дерево со вставкой, удалением и поиском, освоить повороты, изучить префиксное дерево и сравнить производительность AVL-дерева и BST.

## 2. Теоретическое обоснование

AVL-дерево — бинарное дерево поиска, в котором у каждого узла высоты левого и правого поддеревьев отличаются не более чем на 1. Фактор баланса равен высоте левого поддерева минус высота правого.

При нарушении баланса выполняется один из поворотов: правый (перевес слева у левого потомка), левый (перевес справа у правого потомка), левый-правый (у левого потомка перевес справа) или правый-левый (у правого потомка перевес слева).

Префиксное дерево (Trie) хранит строки по символам: общие префиксы слов занимают общие узлы, а конец слова отмечается флагом.

Сжатое префиксное дерево (Radix Tree) объединяет цепочки узлов с единственным потомком в один узел, в котором хранится подстрока. Поэтому узлов получается меньше.

## 3. Постановка задачи

Вариант 13. AVL-дерево: вставка, балансировка, поиск, удаление, объединение двух AVL-деревьев.

Префиксное дерево: вставка, поиск, поиск по префиксу, сжатое префиксное дерево (Radix Tree).

Общее задание: сравнить вставку и поиск в AVL-дереве и BST для N = 1000, 5000, 10000 на случайных и отсортированных данных.

## 4. Листинг программы

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <random>
#include <chrono>
using namespace std;
using namespace chrono;

// ================= AVL-дерево =================
struct Node {
    int key;
    int height = 1;
    Node* left = nullptr;
    Node* right = nullptr;
    Node(int k) : key(k) {}
};

bool showRotations = false; // печатать ли названия поворотов

int height(Node* n) { return n ? n->height : 0; }
int balanceFactor(Node* n) { return height(n->left) - height(n->right); }
void updateHeight(Node* n) { n->height = 1 + max(height(n->left), height(n->right)); }

Node* rightRotate(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

void report(const char* name, int key) {
    if (showRotations) cout << name << " поворот в узле " << key << endl;
}

Node* balance(Node* n) {
    updateHeight(n);
    if (balanceFactor(n) > 1) {
        if (balanceFactor(n->left) < 0) {
            report("Левый-правый", n->key);
            n->left = leftRotate(n->left);
        }
        else report("Правый", n->key);
        return rightRotate(n);
    }
    if (balanceFactor(n) < -1) {
        if (balanceFactor(n->right) > 0) {
            report("Правый-левый", n->key);
            n->right = rightRotate(n->right);
        }
        else report("Левый", n->key);
        return leftRotate(n);
    }
    return n;
}

Node* insert(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    else return root; // повторы не добавляются
    return balance(root);
}

Node* removeNode(Node* root, int key) {
    if (!root) return nullptr;
    if (key < root->key) root->left = removeNode(root->left, key);
    else if (key > root->key) root->right = removeNode(root->right, key);
    else if (!root->left || !root->right) {
        Node* child = root->left ? root->left : root->right;
        delete root;
        return child;
    }
    else {
        Node* m = root->right; // минимум правого поддерева
        while (m->left) m = m->left;
        root->key = m->key;
        root->right = removeNode(root->right, m->key);
    }
    return balance(root);
}

// Поиск (подходит и для AVL, и для BST)
bool search(Node* root, int key) {
    while (root && root->key != key)
        root = key < root->key ? root->left : root->right;
    return root != nullptr;
}

// Вариант 13: объединение - все ключи second добавляются в first
Node* mergeTrees(Node* first, Node* second) {
    if (!second) return first;
    first = mergeTrees(first, second->left);
    first = insert(first, second->key);
    return mergeTrees(first, second->right);
}

void inOrder(Node* n) {
    if (!n) return;
    inOrder(n->left);
    cout << n->key << " ";
    inOrder(n->right);
}

// Корень слева, правое поддерево сверху
void printTree(Node* n, int level = 0) {
    if (!n) return;
    printTree(n->right, level + 1);
    cout << string(level * 6, ' ') << n->key << " (h=" << n->height << ", bf=" << balanceFactor(n) << ")" << endl;
    printTree(n->left, level + 1);
}

// Удаление всего дерева без рекурсии (BST может быть очень высоким)
void destroy(Node* root) {
    while (root) {
        if (root->left) {
            Node* l = root->left;
            root->left = l->right;
            l->right = root;
            root = l;
        }
        else {
            Node* r = root->right;
            delete root;
            root = r;
        }
    }
}

// Обычное BST для сравнения (вставка без рекурсии)
Node* insertBST(Node* root, int key) {
    Node** p = &root;
    while (*p && (*p)->key != key)
        p = key < (*p)->key ? &(*p)->left : &(*p)->right;
    if (!*p) *p = new Node(key);
    return root;
}

// ================= Префиксное дерево (Trie) =================
// слова состоят из строчных латинских букв a-z
struct Trie {
    Trie* child[26] = {};
    bool isEnd = false;

    ~Trie() { for (Trie* c : child) delete c; }

    void insert(const string& word) {
        Trie* cur = this;
        for (char ch : word) {
            if (!cur->child[ch - 'a']) cur->child[ch - 'a'] = new Trie();
            cur = cur->child[ch - 'a'];
        }
        cur->isEnd = true;
    }

    int countNodes() const {
        int n = 1;
        for (Trie* c : child) if (c) n += c->countNodes();
        return n;
    }
};

// ================= Сжатое префиксное дерево (Radix Tree) =================
struct Radix {
    string label;            // часть слова на ребре, ведущем в узел
    bool isEnd = false;
    Radix* child[26] = {};

    Radix(const string& s = "", bool end = false) : label(s), isEnd(end) {}
    ~Radix() { for (Radix* c : child) delete c; }

    void insert(const string& word) {
        if (word.empty()) { isEnd = true; return; }
        Radix*& next = child[word[0] - 'a'];
        if (!next) { next = new Radix(word, true); return; }

        size_t i = 0; // длина общего начала
        while (i < word.size() && i < next->label.size() && word[i] == next->label[i]) i++;

        if (i < next->label.size()) { // разделяем узел
            Radix* middle = new Radix(next->label.substr(0, i));
            next->label = next->label.substr(i);
            middle->child[next->label[0] - 'a'] = next;
            next = middle;
        }
        next->insert(word.substr(i));
    }

    bool search(const string& word) const {
        if (word.empty()) return isEnd;
        Radix* next = child[word[0] - 'a'];
        if (!next || word.compare(0, next->label.size(), next->label) != 0) return false;
        return next->search(word.substr(next->label.size()));
    }

    bool startsWith(const string& prefix) const {
        if (prefix.empty()) return true;
        Radix* next = child[prefix[0] - 'a'];
        if (!next) return false;
        size_t len = min(prefix.size(), next->label.size());
        if (prefix.compare(0, len, next->label, 0, len) != 0) return false;
        return next->startsWith(prefix.substr(len));
    }

    void print(int level = 0) const {
        for (Radix* c : child) {
            if (!c) continue;
            cout << string(level * 4, ' ') << c->label << (c->isEnd ? " *" : "") << endl;
            c->print(level + 1);
        }
    }

    int countNodes() const {
        int n = 1;
        for (Radix* c : child) if (c) n += c->countNodes();
        return n;
    }
};

// ================= Сравнение AVL и BST =================
void compare(const vector<int>& data, Node* (*add)(Node*, int), const char* name) {
    Node* root = nullptr;

    auto t1 = steady_clock::now();
    for (int x : data) root = add(root, x);
    auto t2 = steady_clock::now();
    int found = 0;
    for (int x : data) found += search(root, x);
    auto t3 = steady_clock::now();

    cout << "  " << name << ": вставка " << duration_cast<microseconds>(t2 - t1).count()
         << " мкс, поиск " << duration_cast<microseconds>(t3 - t2).count() << " мкс" << endl;
    if (found != (int)data.size()) cout << "Ошибка поиска!" << endl;
    destroy(root);
}

int main() {
    setlocale(LC_ALL, "ru");

    cout << "=== AVL-дерево: вставка ===" << endl;
    showRotations = true;
    Node* a = nullptr;
    for (int x : { 30, 20, 10, 40, 50, 5, 7, 60, 55 }) a = insert(a, x);
    printTree(a);
    cout << "Поиск 40: " << (search(a, 40) ? "найден" : "не найден") << endl;
    cout << "Поиск 99: " << (search(a, 99) ? "найден" : "не найден") << endl;

    cout << "\n=== Удаление 5 и 20 ===" << endl;
    a = removeNode(a, 5);
    a = removeNode(a, 20);
    printTree(a);

    cout << "\n=== Объединение двух деревьев ===" << endl;
    showRotations = false;
    Node* b = nullptr;
    for (int x : { 15, 25, 35, 40, 65 }) b = insert(b, x);
    cout << "Первое: "; inOrder(a); cout << endl;
    cout << "Второе: "; inOrder(b); cout << endl;
    a = mergeTrees(a, b);
    cout << "Результат: "; inOrder(a); cout << endl;
    printTree(a);
    destroy(a);
    destroy(b);

    cout << "\n=== Radix Tree ===" << endl;
    Trie trie;
    Radix radix;
    for (string w : { "cat", "car", "cart", "catfish", "dog" }) {
        trie.insert(w);
        radix.insert(w);
    }
    radix.print(); // * - конец слова
    for (string w : { "cat", "car", "ca", "cattle" })
        cout << "search(" << w << "): " << (radix.search(w) ? "найдено" : "не найдено") << endl;
    for (string p : { "ca", "catf", "do", "ba" })
        cout << "startsWith(" << p << "): " << (radix.startsWith(p) ? "да" : "нет") << endl;
    cout << "Узлов в Trie: " << trie.countNodes() << ", в Radix Tree: " << radix.countNodes() << endl;

    cout << "\n=== Сравнение AVL и BST ===" << endl;
    mt19937 gen(13);
    for (int n : { 1000, 5000, 10000 }) {
        vector<int> data(n);
        iota(data.begin(), data.end(), 1); // отсортированные числа 1..n

        cout << "N = " << n << ", отсортированные данные" << endl;
        compare(data, insert, "AVL");
        compare(data, insertBST, "BST");

        shuffle(data.begin(), data.end(), gen);
        cout << "N = " << n << ", случайные данные" << endl;
        compare(data, insert, "AVL");
        compare(data, insertBST, "BST");
    }
    return 0;
}
```

## 5. Результаты работы

```text
=== AVL-дерево: вставка ===
Правый поворот в узле 30
Левый поворот в узле 30
Левый-правый поворот в узле 10
Правый-левый поворот в узле 50
                  60 (h=1, bf=0)
            55 (h=2, bf=0)
                  50 (h=1, bf=0)
      40 (h=3, bf=-1)
            30 (h=1, bf=0)
20 (h=4, bf=-1)
            10 (h=1, bf=0)
      7 (h=2, bf=0)
            5 (h=1, bf=0)
Поиск 40: найден
Поиск 99: не найден

=== Удаление 5 и 20 ===
Левый поворот в узле 40
            60 (h=1, bf=0)
      55 (h=3, bf=1)
                  50 (h=1, bf=0)
            40 (h=2, bf=-1)
30 (h=4, bf=-1)
            10 (h=1, bf=0)
      7 (h=2, bf=-1)

=== Объединение двух деревьев ===
Первое: 7 10 30 40 50 55 60 
Второе: 15 25 35 40 65 
Результат: 7 10 15 25 30 35 40 50 55 60 65 
                  65 (h=1, bf=0)
            60 (h=2, bf=-1)
      55 (h=3, bf=0)
                  50 (h=1, bf=0)
            40 (h=2, bf=0)
                  35 (h=1, bf=0)
30 (h=4, bf=0)
                  25 (h=1, bf=0)
            15 (h=2, bf=-1)
      10 (h=3, bf=-1)
            7 (h=1, bf=0)

=== Radix Tree ===
ca
    r *
        t *
    t *
        fish *
dog *
search(cat): найдено
search(car): найдено
search(ca): не найдено
search(cattle): не найдено
startsWith(ca): да
startsWith(catf): да
startsWith(do): да
startsWith(ba): нет
Узлов в Trie: 13, в Radix Tree: 7

=== Сравнение AVL и BST ===
N = 1000, отсортированные данные
  AVL: вставка 48 мкс, поиск 6 мкс
  BST: вставка 3006 мкс, поиск 928 мкс
N = 1000, случайные данные
  AVL: вставка 95 мкс, поиск 17 мкс
  BST: вставка 65 мкс, поиск 26 мкс
N = 5000, отсортированные данные
  AVL: вставка 283 мкс, поиск 50 мкс
  BST: вставка 51835 мкс, поиск 40381 мкс
N = 5000, случайные данные
  AVL: вставка 516 мкс, поиск 117 мкс
  BST: вставка 336 мкс, поиск 194 мкс
N = 10000, отсортированные данные
  AVL: вставка 618 мкс, поиск 112 мкс
  BST: вставка 210715 мкс, поиск 165747 мкс
N = 10000, случайные данные
  AVL: вставка 1157 мкс, поиск 265 мкс
  BST: вставка 798 мкс, поиск 474 мкс
```

### Время выполнения AVL и BST, мкс

| N | Данные | AVL вставка | AVL поиск | BST вставка | BST поиск |
|---|---|---|---|---|---|
| 1000 | отсорт. | 48 | 6 | 3006 | 928 |
| 1000 | случайные | 95 | 17 | 65 | 26 |
| 5000 | отсорт. | 283 | 50 | 51835 | 40381 |
| 5000 | случайные | 516 | 117 | 336 | 194 |
| 10000 | отсорт. | 618 | 112 | 210715 | 165747 |
| 10000 | случайные | 1157 | 265 | 798 | 474 |

Время указано в микросекундах. На отсортированных данных BST вырождается в список: при N = 10000 вставка заняла 210715 мкс, а в AVL — 618 мкс. На случайных данных BST вставляет быстрее (798 против 1157 мкс), так как не тратит время на повороты, а AVL быстрее ищет (265 против 474 мкс).

## 6. Анализ сложности

| Операция | Сложность |
|---|---|
| AVL: вставка, поиск, удаление | O(log n) |
| AVL: объединение (m ключей в n) | O(m log(n + m)) |
| BST: вставка и поиск в среднем | O(log n) |
| BST: вставка и поиск в худшем случае | O(n) |
| Trie и Radix: вставка, поиск, префикс | O(L) |

## 7. Сравнение BST, AVL и Trie

| Характеристика | BST | AVL | Trie |
|---|---|---|---|
| Поиск в среднем | O(log n) | O(log n) | O(L) |
| Вставка в среднем | O(log n) | O(log n) | O(L) |
| Удаление в среднем | O(log n) | O(log n) | O(L) |
| Худший случай | O(n) | O(log n) | O(L) |
| Память | O(n) | O(n) | до O(26 · S) |
| Поиск по префиксу | неудобен | неудобен | O(L) |

L — длина строки или префикса, S — суммарная длина всех слов.

## 8. Ответы на контрольные вопросы

**1. Что такое AVL-дерево? Отличие от BST?**

BST, которое после вставки и удаления само балансируется, поэтому не вырождается в список.

**2. Что такое фактор баланса?**

Разность высот левого и правого поддеревьев; допустимые значения -1, 0, 1.

**3. Какие есть повороты?**

Правый, левый, левый-правый и правый-левый.

**4. Когда применяются правый и левый повороты?**

Правый — фактор баланса 2 и у левого потомка он не меньше 0. Левый — фактор -2 и у правого потомка не больше 0.

**5. Когда применяются двойные повороты?**

Левый-правый — фактор 2, у левого потомка меньше 0. Правый-левый — фактор -2, у правого потомка больше 0.

**6. Сложность операций в AVL?**

Поиск, вставка и удаление — O(log n).

**7. Почему дерево самобалансирующееся?**

После изменения оно на обратном пути рекурсии обновляет высоты и выполняет повороты.

**8. Как часто происходит балансировка при вставке?**

Не при каждой. За одну вставку нужно не более одного одиночного или двойного поворота.

**9. Отличие от красно-чёрного дерева?**

AVL сбалансировано строже: поиск быстрее, но при изменениях поворотов обычно больше.

**10. Когда AVL эффективнее BST?**

При упорядоченных данных и частом поиске.

**11. Что такое Trie и где применяется?**

Дерево для хранения строк по символам: словари, автодополнение, поиск по префиксу.

**12. Сложность поиска в Trie?**

O(L), зависит от длины слова, а не от числа слов.

**13. Trie или хеш-таблица?**

Для точного поиска обычно удобнее хеш-таблица, для префиксов и порядка по алфавиту — Trie.

**14. Как реализовать автодополнение?**

Дойти до узла префикса и обойти его поддерево, собирая все слова.

**15. Недостатки Trie?**

Большой расход памяти: в каждом узле 26 указателей. Radix Tree уменьшает число узлов.

## 9. Выводы

Реализовано AVL-дерево с четырьмя видами поворотов, поиском, удалением и объединением двух деревьев, а также префиксное и сжатое префиксное деревья. Для пяти слов Trie занял 13 узлов, а Radix Tree — 7. Измерения показали, что AVL-дерево сохраняет высокую скорость на отсортированных данных, где обычное BST резко замедляется.
