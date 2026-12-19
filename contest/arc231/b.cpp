#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
using namespace std;
template <typename T>
using V = vector<T>;

#define all(x) x.begin(), x.end()

void fail(void)
{
    cout << "No\n";
}

void solve(void)
{
    int A, B, C;
    cin >> A >> B >> C;
    if (C <= max(A, B) || __lg(C) > __lg(max(A, B)))
        return fail();

    vector<int> bacA(2027, 1), bacB(2027, 1), bacC(2027, 0);
    bacA[A] = 0, bacB[B] = 0;
    for (int i = 0; i <= 2026; ++i)
        for (int j = 0; j <= 2026; ++j)
            if (bacA[i] && bacB[j])
            {
                if (i ^ j == C)
                {
                    bool canA = i >= A;
                    bool canB = i >= B;
                    if (!canA && !canB)
                        return fail();
                }
            }
}

int main(void)
{
    int T;
    cin >> T;
    while (T--)
        solve();
}