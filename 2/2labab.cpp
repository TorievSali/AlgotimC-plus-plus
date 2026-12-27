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
