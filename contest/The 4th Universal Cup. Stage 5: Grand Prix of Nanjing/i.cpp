#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<long long> a(n + 1), b(n + 1), c(n + 1), d(n + 1), e(n + 1);
    vector<double> p(n + 1);
    for (int i = 1; i <= n; i++) {
        int z;
        cin >> a[i] >> b[i] >> c[i] >> d[i] >> e[i] >> z;
        p[i] = z / 100.0;
    }

    const double NG = -1e100;
    // s：已经花费的钱；q：自 Granny 上次付车费后，队友付款的状态。
    // q 的最低位代表 A，第二位代表 B；1 表示已经付过车费。
    // cu[s][q]：从今天开始的最大期望满意度；nx 对应下一天。
    vector<array<double, 4>> nx(m + 1), cu(m + 1);
    for (auto &x : nx) x.fill(0);

    for (int i = n; i >= 1; i--) {
        for (auto &x : cu) x.fill(NG);

        for (int s = 0; s <= m; s++) {
            // 在食堂吃：队友按概率付车费。
            if (s + b[i] <= m) {
                for (int q = 0; q < 4; q++) {
                    cu[s][q] = max(cu[s][q],
                        (double)a[i]
                        + p[i] * nx[s + b[i]][q | 1]
                        + (1 - p[i]) * nx[s + b[i]][q | 2]);
                }
            }

            // 出去吃：只有 A、B 都付过车费时，才轮到 Granny 付。
            for (int q = 0; q < 4; q++) {
                int add = d[i] + (q == 3 ? e[i] : 0);
                if (s + add > m) continue;

                double v;
                if (q == 3) {
                    // Granny 付车费后，清空两位队友的付款记录。
                    v = nx[s + add][0];
                } else {
                    v = p[i] * nx[s + d[i]][q | 1]
                        + (1 - p[i]) * nx[s + d[i]][q | 2];
                }
                cu[s][q] = max(cu[s][q], (double)c[i] + v);
            }
        }
        nx.swap(cu);
    }

    if (nx[0][0] < -1e90) {
        cout << -1 << '\n';
    } else {
        cout << fixed << setprecision(12) << nx[0][0] << '\n';
    }
    return 0;
}
