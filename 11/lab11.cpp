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
