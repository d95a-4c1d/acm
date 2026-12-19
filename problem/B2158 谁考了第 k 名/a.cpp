#include <iostream>
#include <algorithm> // algorithm n.算法
#include <utility>
using namespace std;

const int MAXN = 105;

struct re
{
    int id;
    double score;
    bool operator < (const re &rhs) const
    {
        return score < rhs.score;
    }
};

// 对
pair<double, int> a[MAXN];

int main(void)
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].second >> a[i].first;

    // [a[1], a[n+1])
    sort(a + 1, a + n + 1);
    printf("%d %g", a[n - k + 1].second, a[n - k + 1].first);
}