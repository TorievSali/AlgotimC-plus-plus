#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <climits>
#include <cstdlib>
using namespace std;
using namespace chrono;

const int INF = INT_MAX;
using Matrix = vector<vector<int>>;                  // 0 - ребра нет

// Неориентированное ребро
void addEdge(Matrix& g, int u, int v, int w) { g[u][v] = g[v][u] = w; }

// Дейкстра без оптимизации, O(V^2). В prev записываются предыдущие вершины
vector<int> dijkstra(const Matrix& g, int start, vector<int>& prev) {
    int n = g.size();
    vector<int> dist(n, INF);
    vector<bool> visited(n, false);
    prev.assign(n, -1);
    dist[start] = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;                                  // ближайшая необработанная
        for (int j = 0; j < n; j++)
            if (!visited[j] && (u == -1 || dist[j] < dist[u])) u = j;
        if (dist[u] == INF) break;                   // остальные недостижимы
        visited[u] = true;

        for (int v = 0; v < n; v++)                  // релаксация рёбер
            if (g[u][v] != 0 && dist[u] + g[u][v] < dist[v]) {
                dist[v] = dist[u] + g[u][v];
                prev[v] = u;
            }
    }
    return dist;
}

// Флойд-Уоршелл, O(V^3). next нужна для восстановления путей
Matrix floyd(const Matrix& g, Matrix& next) {
    int n = g.size();
    Matrix dist(n, vector<int>(n, INF));
    next.assign(n, vector<int>(n, -1));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            if (g[i][j] != 0) {
                dist[i][j] = g[i][j];
                next[i][j] = j;
            }
        dist[i][i] = 0;
        next[i][i] = i;
    }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
    return dist;
}

// Путь после Дейкстры. Пустой, если вершина недостижима
vector<int> getPath(int start, int end, const vector<int>& prev) {
    if (start != end && prev[end] == -1) return {};
    vector<int> path;
    for (int v = end; v != -1; v = prev[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

// Путь после Флойда-Уоршелла
vector<int> getPathFloyd(int u, int v, const Matrix& next) {
    if (next[u][v] == -1) return {};
    vector<int> path = {u};
    while (u != v) {
        u = next[u][v];
        path.push_back(u);
    }
    return path;
}

void printPath(const vector<int>& path) {
    if (path.empty()) cout << "пути нет";
    for (int v : path) cout << v << " ";
    cout << endl;
}

// Случайный связный граф: цепочка и дополнительные рёбра
Matrix randomGraph(int n) {
    Matrix g(n, vector<int>(n, 0));
    for (int i = 1; i < n; i++) addEdge(g, i - 1, i, rand() % 100 + 1);
    for (int k = 0; k < 2 * n; k++) {
        int u = rand() % n, v = rand() % n;
        if (u != v) addEdge(g, u, v, rand() % 100 + 1);
    }
    return g;
}

int main() {
    setlocale(LC_ALL, "ru");
    srand(13);

    // Небольшой граф, вершина 5 изолирована
    Matrix g(6, vector<int>(6, 0));
    addEdge(g, 0, 1, 2);
    addEdge(g, 0, 2, 5);
    addEdge(g, 1, 2, 1);
    addEdge(g, 1, 3, 6);
    addEdge(g, 2, 3, 2);
    addEdge(g, 2, 4, 3);
    addEdge(g, 3, 4, 1);

    vector<int> prev;
    vector<int> dist = dijkstra(g, 0, prev);
    cout << "Дейкстра из вершины 0" << endl;
    for (int i = 0; i < 6; i++) {
        cout << "До " << i << ": ";
        if (dist[i] == INF) cout << "недостижима" << endl;
        else {
            cout << dist[i] << ", путь: ";
            printPath(getPath(0, i, prev));
        }
    }

    Matrix next;
    Matrix all = floyd(g, next);
    cout << "\nФлойд-Уоршелл, матрица расстояний" << endl;
    for (auto& row : all) {
        for (int d : row)
            if (d == INF) cout << "-\t";
            else cout << d << "\t";
        cout << endl;
    }
    cout << "Путь 0 - 4: ";
    printPath(getPathFloyd(0, 4, next));

    // Транзитивное замыкание: 1, если из i можно попасть в j
    cout << "\nТранзитивное замыкание" << endl;
    for (auto& row : all) {
        for (int d : row) cout << (d != INF) << " ";
        cout << endl;
    }

    // Большой граф, V = 1000
    Matrix big = randomGraph(1000);
    dist = dijkstra(big, 0, prev);
    cout << "\nГраф на 1000 вершин: расстояние 0 - 999 равно " << dist[999] << endl;
    cout << "Путь: ";
    printPath(getPath(0, 999, prev));

    // Сравнение результатов на 20 вершинах
    Matrix g20 = randomGraph(20);
    int start = rand() % 20;
    dist = dijkstra(g20, start, prev);
    all = floyd(g20, next);
    cout << "\nV = 20, старт " << start << ": результаты "
         << (dist == all[start] ? "совпадают" : "не совпадают") << endl;

    // Среднее время по 100 запускам
    cout << "\nСреднее время (мкс)" << endl;
    cout << "V\tДейкстра\tФлойд-Уоршелл" << endl;
    for (int n : {10, 20, 50, 100}) {
        Matrix m = randomGraph(n);
        long long check = 0;
        auto t0 = high_resolution_clock::now();
        for (int r = 0; r < 100; r++) check += dijkstra(m, 0, prev)[n - 1];
        auto t1 = high_resolution_clock::now();
        for (int r = 0; r < 100; r++) check -= floyd(m, next)[0][n - 1];
        auto t2 = high_resolution_clock::now();
        cout << n << "\t" << duration<double, micro>(t1 - t0).count() / 100
             << "\t\t" << duration<double, micro>(t2 - t1).count() / 100 << endl;
        if (check != 0) cout << "Результаты не совпадают" << endl;
    }
}
