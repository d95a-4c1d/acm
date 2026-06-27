#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
using dbl = double;

int n;
dbl v;
vector<dbl> add, mul;
vector<pair<dbl, dbl>> cache[31][31];

//                       add    mul
void dfs1(int s, int i, int p, int q)
{
    if (p > add.size() || q > mul.size())
        return;
    
    if (i == (n + 1) / 2)
    {
        dbl ans = 0, curr = v;
        auto pa = add.begin(), pm = mul.begin();
        for (int j = 1; j <= (n + 1) / 2; ++j, s >>= 1)
        {
            if (s & 1)
                curr *= *pm++;
            else
                curr += *pa++;
            ans += curr;
        }
        cache[p][q].push_back(make_pair(curr, ans));
        return;
    }

    dfs1(s, i + 1, p + 1, q);
    dfs1(s | 1 << i, i + 1, p, q + 1);
}

void dfs2(int s, int i, int p, int q)
{
    if (p > add.size() || q > mul.size())
        return;
    
    if (i == n / 2)
    {
        dbl ans = 0, curr = v;
        ;
        auto pa = add.end() - p, pm = mul.end() - q;
        for (int j = 1; j <= n / 2; ++j, s >>= 1)
        {
            if (s & 1)
                curr *= *pm++;
            else
                curr += *pa++;
            ans += curr;
        }
        cache[p][q].push_back(make_pair(curr, ans));
        return;
    }

    dfs1(s, i + 1, p + 1, q);
    dfs1(s | 1 << i, i + 1, p, q + 1);
}

int main(void)
{
    cin >> n >> v;
    for (int i = 0; i < n; ++i)
    {
        string op;
        dbl x;
        cin >> op >> x;
        if (op == "+")
            add.push_back(x);
        else
            mul.push_back(x);
    }
    sort(add.begin(), add.end(), greater<>());
    sort(mul.begin(), mul.end(), greater<>());
}