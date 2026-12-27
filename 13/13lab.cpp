#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <climits>
#include <random>
#include <chrono>
using namespace std;
using namespace chrono;

struct Edge {
    int u, v, w;
};

// Система непересекающихся множеств
struct DSU {
    vector<int> parent, rnk;

    DSU(int n) : parent(n), rnk(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]); // сжатие пути
        return parent[x];
    }

    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false; // ребро образует цикл
        if (rnk[x] < rnk[y]) swap(x, y);
        parent[y] = x;
        if (rnk[x] == rnk[y]) rnk[x]++;
        return true;
    }
};

// Алгоритм Прима без оптимизации, O(V^2). Возвращает -1, если граф не связный
int primMST(const vector<vector<int>>& g, bool print) {
    int V = g.size();
    vector<int> minEdge(V, INT_MAX), parent(V, -1);
    vector<bool> used(V, false);
    int total = 0;
    minEdge[0] = 0;

    for (int i = 0; i < V; i++) {
        int u = -1;
        for (int j = 0; j < V; j++)
            if (!used[j] && (u == -1 || minEdge[j] < minEdge[u])) u = j;

        if (minEdge[u] == INT_MAX) return -1;

        used[u] = true;
        total += minEdge[u];
        if (print && parent[u] != -1)
            cout << "  " << parent[u] << " - " << u << " (вес " << minEdge[u] << ")" << endl;

        for (int v = 0; v < V; v++)
            if (g[u][v] != 0 && !used[v] && g[u][v] < minEdge[v]) {
                minEdge[v] = g[u][v];
                parent[v] = u;
            }
    }
    return total;
}

// Алгоритм Краскала: строит минимальный остовный лес
vector<Edge> kruskal(vector<Edge> edges, DSU& dsu) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });

    vector<Edge> result;
    for (const Edge& e : edges)
        if (dsu.unite(e.u, e.v)) result.push_back(e);
    return result;
}

// Задача о прокладке сетей
void buildNetwork(const vector<string>& city, const vector<Edge>& roads) {
    int n = city.size();
    DSU dsu(n);
    vector<Edge> mst = kruskal(roads, dsu);

    int cost = 0;
    cout << "Дороги для строительства:" << endl;
    for (const Edge& e : mst) {
        cout << "  " << city[e.u] << "-" << city[e.v] << " (" << e.w << ")" << endl;
        cost += e.w;
    }
    cout << "Минимальная стоимость: " << cost << endl;

    if ((int)mst.size() == n - 1) return;

    // компонент столько, сколько вершин минус рёбер леса
    cout << "Граф не связный, компонент: " << n - mst.size() << endl;
    for (int root = 0; root < n; root++) {
        if (dsu.find(root) != root) continue;
        cout << "  {";
        for (int i = 0; i < n; i++)
            if (dsu.find(i) == root) cout << " " << city[i];
        cout << " }" << endl;
    }
}

// Случайный связный граф
void generate(int V, int density, vector<vector<int>>& g, vector<Edge>& edges) {
    mt19937 gen(13);
    uniform_int_distribution<int> weight(1, 1000), chance(1, 100);
    g.assign(V, vector<int>(V, 0));
    edges.clear();

    for (int i = 0; i < V; i++)
        for (int j = i + 1; j < V; j++)
            if (j == i + 1 || chance(gen) <= density) { // цепочка гарантирует связность
                int w = weight(gen);
                g[i][j] = g[j][i] = w;
                edges.push_back({ i, j, w });
            }
}

int main() {
    setlocale(LC_ALL, "ru");

    cout << "=== Алгоритм Прима (проверка) ===" << endl;
    vector<vector<int>> small(5, vector<int>(5, 0));
    for (Edge e : vector<Edge>{ {0,1,2}, {0,3,6}, {1,2,3}, {1,3,8}, {1,4,5}, {2,4,7}, {3,4,9} })
        small[e.u][e.v] = small[e.v][e.u] = e.w;
    int w = primMST(small, true);
    cout << "Вес MST: " << w << endl;

    cout << "\n=== Прокладка сетей: связный граф ===" << endl;
    vector<string> city = { "A", "B", "C", "D", "E", "F" };
    vector<Edge> roads = { {0,1,4}, {0,2,3}, {1,2,2}, {1,3,2}, {2,4,3}, {3,4,5}, {4,5,5} };
    buildNetwork(city, roads);

    cout << "\n=== Прокладка сетей: несколько компонент ===" << endl;
    city.insert(city.end(), { "G", "H", "K" });
    roads.push_back({ 6, 7, 4 }); // G-H, город K без дорог
    buildNetwork(city, roads);

    cout << "\n=== Сравнение при V = 500 ===" << endl;
    for (int density : { 5, 20, 60, 90 }) {
        vector<vector<int>> g;
        vector<Edge> edges;
        generate(500, density, g, edges);

        auto t1 = steady_clock::now();
        int prim = primMST(g, false);
        auto t2 = steady_clock::now();
        DSU dsu(500);
        vector<Edge> mst = kruskal(edges, dsu);
        auto t3 = steady_clock::now();

        int krus = 0;
        for (const Edge& e : mst) krus += e.w;

        cout << "Плотность " << density << "%, рёбер " << edges.size() << endl;
        cout << "  Прим:    вес " << prim << ", время " << duration_cast<microseconds>(t2 - t1).count() << " мкс" << endl;
        cout << "  Краскал: вес " << krus << ", время " << duration_cast<microseconds>(t3 - t2).count() << " мкс" << endl;
    }
    return 0;
}
