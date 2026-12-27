#include <iostream>
#include <chrono>
#include <cstdlib>
using namespace std;
using namespace chrono;

// Слияние отсортированных частей [left..mid] и [mid+1..right]
void merge(int a[], int temp[], int left, int mid, int right) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right)
        temp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= mid) temp[k++] = a[i++];
    while (j <= right) temp[k++] = a[j++];
    for (k = left; k <= right; k++) a[k] = temp[k];
}

// Конец упорядоченного участка, который начинается с start
int runEnd(const int a[], int start, int n) {
    while (start + 1 < n && a[start] <= a[start + 1]) start++;
    return start;
}

// Естественная сортировка слиянием: сливаем уже упорядоченные участки
void naturalMergeSort(int a[], int n) {
    if (n < 2) return;
    int* temp = new int[n];
    while (runEnd(a, 0, n) < n - 1) {          // пока участков больше одного
        int left = 0;
        while (left < n) {
            int mid = runEnd(a, left, n);
            if (mid == n - 1) break;           // остался участок без пары
            int right = runEnd(a, mid + 1, n);
            merge(a, temp, left, mid, right);
            left = right + 1;
        }
    }
    delete[] temp;
}

// Быстрая сортировка, опорный элемент - медиана из трёх
void quickSort(int a[], int low, int high) {
    if (low >= high) return;
    int mid = low + (high - low) / 2;
    if (a[mid] < a[low]) swap(a[mid], a[low]);
    if (a[high] < a[low]) swap(a[high], a[low]);
    if (a[high] < a[mid]) swap(a[high], a[mid]);
    int pivot = a[mid];

    int i = low, j = high;
    while (i <= j) {
        while (a[i] < pivot) i++;
        while (a[j] > pivot) j--;
        if (i <= j) swap(a[i++], a[j--]);
    }
    quickSort(a, low, j);
    quickSort(a, i, high);
}

void quickSortAll(int a[], int n) { quickSort(a, 0, n - 1); }

// Восстановление свойства кучи для элемента i
void heapify(int a[], int n, int i) {
    int largest = i, left = 2 * i + 1, right = 2 * i + 2;
    if (left < n && a[left] > a[largest]) largest = left;
    if (right < n && a[right] > a[largest]) largest = right;
    if (largest != i) {
        swap(a[i], a[largest]);
        heapify(a, n, largest);
    }
}

// Пирамидальная сортировка
void heapSort(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify(a, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(a[0], a[i]);
        heapify(a, i, 0);
    }
}

// Время сортировки копии массива в микросекундах (-1 при ошибке)
long long measure(void (*sortFunc)(int[], int), const int src[], int n) {
    int* a = new int[n];
    for (int i = 0; i < n; i++) a[i] = src[i];

    auto start = high_resolution_clock::now();
    sortFunc(a, n);
    auto end = high_resolution_clock::now();

    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) { delete[] a; return -1; }
    delete[] a;
    return duration_cast<microseconds>(end - start).count();
}

int main() {
    setlocale(LC_ALL, "ru");

    int demo[] = {4, 10, 3, 5, 1, 7, 8, 2};
    cout << "Исходный массив: ";
    for (int x : demo) cout << x << " ";
    naturalMergeSort(demo, 8);
    cout << "\nОтсортированный: ";
    for (int x : demo) cout << x << " ";
    cout << endl;

    const char* types[] = {"Случайный", "Почти отсортированный", "Обратный"};
    for (int type = 0; type < 3; type++) {
        cout << "\n" << types[type] << " массив (мкс)" << endl;
        cout << "N\tБыстрая\tСлиянием\tПирамидальная" << endl;
        for (int n : {1000, 10000, 100000}) {
            int* a = new int[n];
            for (int i = 0; i < n; i++)
                a[i] = type == 0 ? rand() : type == 1 ? i : n - i;
            if (type == 1)                       // около 1% перестановок
                for (int k = 0; k < n / 100; k++) swap(a[rand() % n], a[rand() % n]);

            cout << n << "\t" << measure(quickSortAll, a, n)
                 << "\t" << measure(naturalMergeSort, a, n)
                 << "\t\t" << measure(heapSort, a, n) << endl;
            delete[] a;
        }
    }
}
