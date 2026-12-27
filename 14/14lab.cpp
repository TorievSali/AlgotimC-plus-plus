#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> weight, value;
vector<vector<double>> memo;   // лучшая ценность, -1 = не вычислено
vector<vector<int>> part;      // сколько единиц веса предмета взято

// Дробный рюкзак: предметы 0..i, свободное место w
double knapsack(int i, int w) {
    if (i < 0 || w == 0) return 0;
    if (memo[i][w] >= 0) return memo[i][w];

    for (int k = 0; k <= min(w, weight[i]); k++) {
        double v = knapsack(i - 1, w - k) + (double)value[i] * k / weight[i];
        if (v > memo[i][w]) {
            memo[i][w] = v;
            part[i][w] = k;
        }
    }
    return memo[i][w];
}

// Чтение строки и разбиение на слова
vector<string> readWords() {
    string line, word;
    getline(cin, line);
    istringstream in(line);
    vector<string> words;
    while (in >> word) words.push_back(word);
    return words;
}

// LCS для векторов строк табличным методом
void lcs(const vector<string>& X, const vector<string>& Y) {
    int m = X.size(), n = Y.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = X[i - 1] == Y[j - 1] ? dp[i - 1][j - 1] + 1
                                            : max(dp[i - 1][j], dp[i][j - 1]);

    for (auto& row : dp) {
        for (int x : row) cout << setw(3) << x;
        cout << endl;
    }

    // восстановление подпоследовательности
    vector<string> result;
    for (int i = m, j = n; i > 0 && j > 0; ) {
        if (X[i - 1] == Y[j - 1]) {
            result.push_back(X[i - 1]);
            i--;
            j--;
        }
        else if (dp[i - 1][j] > dp[i][j - 1]) i--;
        else j--;
    }
    reverse(result.begin(), result.end());

    cout << "Длина LCS: " << dp[m][n] << endl << "LCS: ";
    for (const string& s : result) cout << s << " ";
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "ru");

    int n, W;
    cout << "N: ";
    cin >> n;
    cout << "W: ";
    cin >> W;
    if (!cin || n <= 0 || W <= 0) {
        cout << "Ошибка ввода" << endl;
        return 1;
    }

    weight.resize(n);
    value.resize(n);
    for (int i = 0; i < n; i++) {
        cout << "Вес и ценность " << i << ": ";
        cin >> weight[i] >> value[i];
        if (!cin || weight[i] <= 0 || value[i] < 0) {
            cout << "Ошибка ввода" << endl;
            return 1;
        }
    }

    memo.assign(n, vector<double>(W + 1, -1));
    part.assign(n, vector<int>(W + 1, 0));
    double best = knapsack(n - 1, W);

    cout << fixed << setprecision(1);
    for (int i = 0; i < n; i++) {
        for (int w = 1; w <= W; w++) {
            if (memo[i][w] < 0) cout << setw(6) << "-";
            else cout << setw(6) << memo[i][w];
        }
        cout << endl;
    }

    cout << "Стоимость: " << best << endl;
    for (int i = n - 1, w = W; i >= 0 && w > 0; i--) {
        int k = part[i][w];
        if (k > 0)
            cout << "Предмет " << i << ": взято " << k << " из " << weight[i] << endl;
        w -= k;
    }

    cin.ignore(1000, '\n');
    cout << "X: ";
    vector<string> X = readWords();
    cout << "Y: ";
    vector<string> Y = readWords();
    lcs(X, Y);

    return 0;
}
