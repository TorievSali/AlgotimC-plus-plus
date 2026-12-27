# Лабораторная работа №11. Представление графов. DFS и BFS

**Студент:** Ториев Сали Алиевич

**Группа:** ПИЖ-б-о-25-1

**Вариант:** 13

**Технология:** C++

**Репозиторий:** https://github.com/TorievSali/AlgotimC-plus-plus

---

## 1. Цель работы

Изучить список смежности, реализовать обходы DFS и BFS, поиск компонент связности, кратчайшего и эйлерова пути.

## 2. Теоретическое обоснование

Граф состоит из вершин и рёбер. В неориентированном графе ребро можно пройти в обе стороны.

Матрица смежности — таблица V × V, она занимает O(V²) памяти. Список смежности хранит для каждой вершины её соседей и занимает O(V + E) памяти.

DFS идёт вглубь, пока есть непосещённые соседи, затем возвращается. BFS обходит вершины по уровням с помощью очереди и находит кратчайший путь в невзвешенном графе.

Эйлеров путь проходит по каждому ребру ровно один раз. Он существует, если все рёбра лежат в одной компоненте, а вершин нечётной степени 0 или 2.

## 3. Постановка задачи (Вариант 13)

- Часть 1: список смежности, неориентированный граф с удалением рёбер.
- Часть 2: DFS (рекурсивный) и BFS, найти эйлеров путь.
- Часть 3: компоненты связности и кратчайший путь между выбранной парой вершин. Дополнительно реализован итеративный DFS.

## 4. Листинг программы (`lab11.cpp`)

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <algorithm>
using namespace std;

// Неориентированный граф на списке смежности
class Graph {
    vector<vector<int>> adj;

    bool valid(int v) const { return v >= 0 && v < (int)adj.size(); }

    // Рекурсивный обход в глубину, посещённые вершины записываются в order
    void dfs(int v, vector<bool>& visited, vector<int>& order) const {
        visited[v] = true;
        order.push_back(v);
        for (int u : adj[v])
            if (!visited[u]) dfs(u, visited, order);
    }

public:
    Graph(int n) : adj(n) {}

    bool hasEdge(int u, int v) const {
        return valid(u) && valid(v) && find(adj[u].begin(), adj[u].end(), v) != adj[u].end();
    }

    // Петли и повторные рёбра не добавляются
    bool addEdge(int u, int v) {
        if (!valid(u) || !valid(v) || u == v || hasEdge(u, v)) return false;
        adj[u].push_back(v);
        adj[v].push_back(u);
        return true;
    }

    bool removeEdge(int u, int v) {
        if (!hasEdge(u, v)) return false;
        adj[u].erase(find(adj[u].begin(), adj[u].end(), v));
        adj[v].erase(find(adj[v].begin(), adj[v].end(), u));
        return true;
    }

    void print() const {
        if (adj.empty()) cout << "Граф пуст" << endl;
        for (size_t i = 0; i < adj.size(); i++) {
            cout << i << ": ";
            for (int u : adj[i]) cout << u << " ";
            cout << endl;
        }
    }

    vector<int> dfsRecursive(int start) const {
        vector<bool> visited(adj.size(), false);
        vector<int> order;
        if (valid(start)) dfs(start, visited, order);
        return order;
    }

    vector<int> dfsIterative(int start) const {
        vector<bool> visited(adj.size(), false);
        vector<int> order;
        if (!valid(start)) return order;
        stack<int> st;
        st.push(start);
        while (!st.empty()) {
            int v = st.top();
            st.pop();
            if (visited[v]) continue;
            visited[v] = true;
            order.push_back(v);
            for (int i = (int)adj[v].size() - 1; i >= 0; i--)
                if (!visited[adj[v][i]]) st.push(adj[v][i]);
        }
        return order;
    }

    vector<int> bfs(int start) const {
        vector<bool> visited(adj.size(), false);
        vector<int> order;
        if (!valid(start)) return order;
        queue<int> q;
        q.push(start);
        visited[start] = true;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            order.push_back(v);
            for (int u : adj[v])
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
        }
        return order;
    }

    void printComponents() const {
        if (adj.empty()) cout << "Граф пуст" << endl;
        vector<bool> visited(adj.size(), false);
        int number = 0;
        for (size_t i = 0; i < adj.size(); i++) {
            if (visited[i]) continue;
            vector<int> component;
            dfs(i, visited, component);
            cout << "Компонента " << ++number << ": ";
            for (int v : component) cout << v << " ";
            cout << endl;
        }
    }

    // Кратчайший путь (BFS). Пустой вектор, если пути нет
    vector<int> shortestPath(int start, int end) const {
        vector<int> path;
        if (!valid(start) || !valid(end)) return path;
        vector<int> prev(adj.size(), -1);
        vector<bool> visited(adj.size(), false);
        queue<int> q;
        q.push(start);
        visited[start] = true;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int u : adj[v])
                if (!visited[u]) {
                    visited[u] = true;
                    prev[u] = v;
                    q.push(u);
                }
        }
        if (!visited[end]) return path;
        for (int v = end; v != -1; v = prev[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        return path;
    }

    // Эйлеров путь (алгоритм Хирхольцера). Пустой вектор, если пути нет
    vector<int> eulerPath() const {
        int start = -1, odd = 0;
        size_t degreeSum = 0;
        for (size_t i = 0; i < adj.size(); i++) {
            degreeSum += adj[i].size();
            if (adj[i].size() % 2 == 1) {
                if (odd == 0) start = i;           // начинаем с нечётной вершины
                odd++;
            } else if (start == -1 && !adj[i].empty()) {
                start = i;
            }
        }
        if (start == -1 || (odd != 0 && odd != 2)) return {};

        Graph copy = *this;                        // рёбра удаляются из копии
        stack<int> st;
        vector<int> path;
        st.push(start);
        while (!st.empty()) {
            int v = st.top();
            if (copy.adj[v].empty()) {
                path.push_back(v);
                st.pop();
            } else {
                int u = copy.adj[v].front();
                copy.removeEdge(v, u);
                st.push(u);
            }
        }
        if (path.size() != degreeSum / 2 + 1) return {};   // рёбра не связаны
        reverse(path.begin(), path.end());
        return path;
    }
};

void show(const char* title, const vector<int>& v) {
    cout << title << ": ";
    if (v.empty()) cout << "не существует";
    for (int x : v) cout << x << " ";
    cout << endl;
}

void report(const Graph& g) {
    g.print();
    show("DFS рекурсивный", g.dfsRecursive(0));
    show("DFS итеративный", g.dfsIterative(0));
    show("BFS", g.bfs(0));
    g.printComponents();
    show("Кратчайший путь 0 - 3", g.shortestPath(0, 3));
    show("Эйлеров путь", g.eulerPath());
}

int main() {
    setlocale(LC_ALL, "ru");

    Graph g(7);
    int edges[][2] = {{0, 1}, {1, 2}, {2, 3}, {0, 5}, {5, 4}, {4, 6}, {3, 6}};
    for (auto& e : edges) g.addEdge(e[0], e[1]);

    cout << "Исходный граф" << endl;
    report(g);

    g.removeEdge(0, 1);
    cout << "\nПосле удаления ребра 0-1" << endl;
    report(g);

    g.removeEdge(3, 6);
    cout << "\nПосле удаления ребра 3-6" << endl;
    report(g);

    cout << "\nПустой граф" << endl;
    Graph empty(0);
    empty.print();
    show("Эйлеров путь", empty.eulerPath());
}
```

### Анализ сложности

| Операция | Сложность |
|---|---|
| Проверка наличия ребра | O(deg u) |
| Добавление ребра (с проверкой повтора) | O(deg u) |
| Удаление ребра | O(deg u + deg v) |
| DFS, BFS | O(V + E) |
| DFS итеративный | O(V + E), стек O(E) |
| Компоненты связности | O(V + E) |
| Кратчайший путь | O(V + E) |
| Эйлеров путь (эта реализация) | O(V + сумма deg²) |

## 5. Результаты работы

![Исходный граф](graph.png)

Рисунок 1 — Исходный граф

![Вывод программы](screenshots/skrin1.png)

Рисунок 2 — Вывод программы

## 6. Ответы на контрольные вопросы

**1. Что такое граф? Из каких элементов он состоит?**

Набор вершин и соединяющих их рёбер.

**2. Чем отличается ориентированный граф от неориентированного?**

В ориентированном у рёбер есть направление.

**3. Что такое матрица смежности? Каковы её достоинства и недостатки?**

Таблица V × V. Проверка ребра за O(1), но память O(V²).

**4. Что такое список смежности? Каковы его достоинства и недостатки?**

Для каждой вершины список соседей. Память O(V + E), но проверка ребра за O(deg u).

**5. В каких случаях лучше использовать матрицу смежности, а в каких - список смежности?**

Матрицу для плотных графов, список для разреженных.

**6. Какова сложность проверки наличия ребра в матрице смежности? В списке смежности?**

O(1) и O(deg u).

**7. Какова сложность перебора всех соседей вершины в матрице смежности? В списке смежности?**

O(V) и O(deg u).

**8. Что такое поиск в глубину (DFS)? Как он работает?**

Обход вглубь по непосещённым соседям с возвратом в тупике.

**9. Какие задачи решаются с помощью DFS?**

Компоненты связности, поиск циклов, топологическая сортировка, мосты и точки сочленения.

**10. Что такое поиск в ширину (BFS)? Как он работает?**

Обход по уровням: вершина берётся из очереди, её непосещённые соседи добавляются в очередь.

**11. Какие задачи решаются с помощью BFS?**

Кратчайший путь в невзвешенном графе, расстояния, компоненты связности.

**12. В чём отличие рекурсивной реализации DFS от итеративной?**

Рекурсивная использует стек вызовов, итеративная — собственный стек.

**13. Почему BFS находит кратчайший путь в невзвешенном графе, а DFS - нет?**

BFS посещает вершины в порядке расстояния от начала, а DFS может прийти к вершине длинным путём.

**14. Как найти компоненты связности графа с помощью DFS?**

Запускать DFS из каждой ещё не посещённой вершины: один запуск даёт одну компоненту.

**15. Как проверить наличие цикла в графе с помощью DFS?**

В неориентированном графе цикл есть, если найден посещённый сосед, не являющийся родителем.

## 7. Вывод

Реализован неориентированный граф на списке смежности с добавлением и удалением рёбер. Выполнены обходы DFS и BFS, найдены компоненты связности и кратчайший путь. В исходном графе-цикле найден эйлеров цикл, после удаления ребра 0-1 — эйлеров путь, а после удаления ребра 3-6 граф распался на две компоненты и эйлерова пути нет.

## 8. Список использованных источников

- Документация C++ (cppreference): https://en.cppreference.com/
