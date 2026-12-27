#include <iostream>
#include <chrono>
#include <cstdlib>
using namespace std;
using namespace chrono;

// Задача 1. Факториал, O(n)
long long factorial(int n) {
    if (n <= 1) return 1;                        // базовый случай
    return n * factorial(n - 1);
}

// Задача 2. Числа Фибоначчи, O(2^n)
int fib(int n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

// Задача 3. Определитель 2x2 разложением по первой строке
int det(int m[][2], int n) {
    if (n == 1) return m[0][0];
    int minor1[1][2] = {{m[1][1]}};
    int minor2[1][2] = {{m[1][0]}};
    return m[0][0] * det(minor1, 1) - m[0][1] * det(minor2, 1);
}

// Задача 4. Ханойские башни с подсчётом ходов, O(2^n)
void hanoi(int n, char from, char to, char aux, int& moves) {
    if (n == 0) return;
    hanoi(n - 1, from, aux, to, moves);
    moves++;
    cout << moves << ". Диск " << n << ": " << from << " -> " << to << endl;
    hanoi(n - 1, aux, to, from, moves);
}

// Пузырьковая сортировка
void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        if (!swapped) break;                     // массив уже отсортирован
    }
}

// Сортировка вставками
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

// Сортировка выбором
void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[minIndex]) minIndex = j;
        swap(a[i], a[minIndex]);
    }
}

// Рекурсивная сортировка выбором: максимум ставим в конец
void selectionSortRec(int a[], int n) {
    if (n <= 1) return;
    int maxIndex = 0;
    for (int i = 1; i < n; i++)
        if (a[i] > a[maxIndex]) maxIndex = i;
    swap(a[maxIndex], a[n - 1]);
    selectionSortRec(a, n - 1);
}

// Сортирует копию массива и выводит время
void test(const char* name, void (*sortFunc)(int[], int), const int src[], int n) {
    int* a = new int[n];
    for (int i = 0; i < n; i++) a[i] = src[i];

    auto start = high_resolution_clock::now();
    sortFunc(a, n);
    auto end = high_resolution_clock::now();

    bool ok = true;
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) ok = false;

    cout << name << ": " << duration_cast<microseconds>(end - start).count()
         << " мкс" << (ok ? "" : " (ошибка сортировки)") << endl;
    delete[] a;
}

int main() {
    setlocale(LC_ALL, "ru");

    cout << "Факториал 5: " << factorial(5) << endl;
    cout << "Фибоначчи 10: " << fib(10) << endl;

    int m[2][2] = {{3, 8}, {4, 6}};
    cout << "Определитель: " << det(m, 2) << endl;

    int moves = 0;
    cout << "\nХанойские башни, 3 диска" << endl;
    hanoi(3, 'A', 'C', 'B', moves);
    cout << "Всего ходов: " << moves << endl;

    const int N = 10000;
    int arr[N];
    for (int i = 0; i < N; i++) arr[i] = rand() % N;

    cout << "\nСортировка " << N << " элементов" << endl;
    test("Пузырьковая", bubbleSort, arr, N);
    test("Вставками", insertionSort, arr, N);
    test("Выбором", selectionSort, arr, N);
    test("Выбором (рекурсивная)", selectionSortRec, arr, N);
}
