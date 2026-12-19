#include <cstdio>
#include <vector>
using namespace std;

struct mat
{
    int n;
    vector<vector<int>> v;
    mat(int _n) : n(_n), v(n, vector<int>(n)){}
    mat operator & (const mat &a) const
    {
        mat res(n);
        for(int i = 0; i < n; ++i)
            for(int j = 0; j < n; ++j)
                res.v[i][j] = v[i][j] != a.v[i][j];
        return res;
    }
    mat sum(void)
    {
        mat res(n);
        for(int i = 0; i < n; ++i)
            for(int j = 0; j < n; ++j)
                res.v[i][j] = v[i][j];
        for(int i = 1; i < n; ++i)
            for(int j = 1; j < n; ++j)
                res.v[i][j] += res.v[i-1][j-1] - res.v[i-1][j] - res.v[i][j-1];
        return res;
    }
    bool check(int i, int j, int m)
    {
        if(i + m - 1 >= n || j + m - 1 >= n) return false;
        int sum = v[i + m - 1][j + m - 1];
        if(i > 0) sum -= v[i - 1][j + m - 1];
        if(j > 0) sum -= v[i + m - 1][j - 1];
        if(i > 0 && j > 0) sum += v[i - 1][j - 1];
        return sum == 0;
    }
};

int main(void)
{
    int n;
    scanf("%d", &n);
    mat a(n), b(n);
    for(auto &i : a.v)
        for(auto &j : i)
            scanf("%d", &j);
    for(auto &i : b.v)
        for(auto &j : i)
            scanf("%d", &j);
    mat s = (a & b).sum();
    for(int i = 0; i < n; ++i)
        for(int j = 0; j < n; ++j)
            for(int k = n; k >= 1; --k)
                if(s.check(i, j, k))
                    return printf("%d\n", k), 0;
    return printf("%d\n", 0), 0;
}