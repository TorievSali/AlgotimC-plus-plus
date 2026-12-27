#include <iostream>
#include <cstdlib>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    Node* left = nullptr;
    Node* right = nullptr;
    Node(int value) : data(value) {}
};

// Вставка (повторы не добавляются)
Node* insert(Node* root, int key) {
    if (root == nullptr) return new Node(key);
    if (key < root->data) root->left = insert(root->left, key);
    else if (key > root->data) root->right = insert(root->right, key);
    return root;
}

// Поиск
bool search(Node* root, int key) {
    if (root == nullptr) return false;
    if (root->data == key) return true;
    return search(key < root->data ? root->left : root->right, key);
}

Node* findMin(Node* root) {
    while (root->left != nullptr) root = root->left;
    return root;
}

Node* findMax(Node* root) {
    while (root->right != nullptr) root = root->right;
    return root;
}

// Удаление узла
Node* removeNode(Node* root, int key) {
    if (root == nullptr) return nullptr;

    if (key < root->data) root->left = removeNode(root->left, key);
    else if (key > root->data) root->right = removeNode(root->right, key);
    else if (root->left == nullptr || root->right == nullptr) {
        // нет потомков или только один
        Node* child = root->left ? root->left : root->right;
        delete root;
        return child;
    }
    else {
        // два потомка: берём минимум из правого поддерева
        root->data = findMin(root->right)->data;
        root->right = removeNode(root->right, root->data);
    }
    return root;
}

// Симметричный обход
void inOrder(Node* root) {
    if (root == nullptr) return;
    inOrder(root->left);
    cout << root->data << " ";
    inOrder(root->right);
}

int height(Node* root) {
    if (root == nullptr) return 0;
    return 1 + max(height(root->left), height(root->right));
}

// Вариант 13: сумма узлов в диапазоне [a, b]
int rangeSum(Node* root, int a, int b) {
    if (root == nullptr) return 0;
    if (root->data < a) return rangeSum(root->right, a, b);
    if (root->data > b) return rangeSum(root->left, a, b);
    return root->data + rangeSum(root->left, a, b) + rangeSum(root->right, a, b);
}

// Вывод дерева "на боку": корень слева, правое поддерево сверху
void printTree(Node* root, int level = 0) {
    if (root == nullptr) return;
    printTree(root->right, level + 1);
    for (int i = 0; i < level; i++) cout << "    ";
    cout << root->data << endl;
    printTree(root->left, level + 1);
}

// Освобождение памяти
void destroy(Node* root) {
    if (root == nullptr) return;
    destroy(root->left);
    destroy(root->right);
    delete root;
}

struct BST {
    Node* root = nullptr;
    ~BST() { destroy(root); }
};

int main() {
    setlocale(LC_ALL, "ru");
    srand(13);
    BST tree;

    // 20 разных случайных чисел от 1 до 99
    int count = 0;
    while (count < 20) {
        int x = rand() % 99 + 1;
        if (!search(tree.root, x)) {
            tree.root = insert(tree.root, x);
            count++;
        }
    }

    cout << "Дерево:" << endl;
    printTree(tree.root);
    cout << "Симметричный обход: ";
    inOrder(tree.root);
    cout << endl;
    cout << "Минимум: " << findMin(tree.root)->data << endl;
    cout << "Максимум: " << findMax(tree.root)->data << endl;
    cout << "Высота: " << height(tree.root) << endl;

    int a, b;
    cout << "Введите границы диапазона: ";
    if (!(cin >> a >> b)) {
        cout << "Ошибка ввода" << endl;
        return 1;
    }
    if (a > b) swap(a, b);
    cout << "Сумма узлов в [" << a << "; " << b << "]: " << rangeSum(tree.root, a, b) << endl;

    int key;
    cout << "Введите элемент для удаления: ";
    if (!(cin >> key)) {
        cout << "Ошибка ввода" << endl;
        return 1;
    }

    if (search(tree.root, key)) {
        tree.root = removeNode(tree.root, key);
        cout << "Дерево после удаления " << key << ":" << endl;
        printTree(tree.root);
        cout << "Симметричный обход: ";
        inOrder(tree.root);
        cout << endl;
    }
    else {
        cout << "Элемент " << key << " не найден" << endl;
    }

    return 0;
}
