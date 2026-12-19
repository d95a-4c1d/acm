#include <iostream>
#include <vector>
#include <algorithm>
#include <bitset>
using namespace std;

const size_t N = 40 * 40;
using BS = bitset<N>;

template <typename T>
using V = vector<T>;

struct Encoder
{
    int n, m;
    int idx(int i, int j)
    {
        return i * m + j;
    }
    BS bs(int i, int j)
    {
        BS bs;
        bs[idx(i, j)] = 1;
        if (i - 1 >= 0)
            bs[idx(i - 1, j)] = 1;
        if (i + 1 < n)
            bs[idx(i + 1, j)] = 1;
        if (j - 1 >= 0)
            bs[idx(i, j - 1)] = 1;
        if (j + 1 < m)
            bs[idx(i, j + 1)] = 1;
        return bs;
    }
};

struct Decoder
{
    int n, m;
    pair<int, int> operator()(int idx)
    {
        return {idx / m, idx % m};
    }
};

void dbg_mat(const V<BS>& mat, int lim)
{
    for (size_t i = 0; i < mat.size(); ++i)
    {
        for (int j = 0; j < lim; ++j)
            cout << mat[i][j] << ' ';
        cout << '\n';
    }
}

V<bool> gauss(V<BS> mat)
{
    int n = mat.size();
    // dbg_mat(mat, n);
    // cout << "----------------\n";
    for (int i = 0; i < n; ++i)
    {
        int cur = i;
        
        while (cur < n && !mat[cur].test(i))
            ++cur;
        if (cur >= n)
            continue;
        if (cur != i)
            swap(mat[cur], mat[i]);
        for (int j = 0; j < n; ++j)
            if (j != i && mat[j].test(i))
                mat[j] ^= mat[i];
    }
    // dbg_mat(mat, n);
    // cout << "----------------\n";
    V<bool> ans(n);
    for (int i = 0; i < n; ++i)
        if (!mat[i].test(i))
        {
            for (int j = 0; j < n; ++j)
                ans[j] = mat[j].test(i);
            ans[i] = 1;
            break;
        }
    return ans;
}

void dbg_ans(const V<bool> &ans)
{
    for (size_t i = 0; i < ans.size(); ++i)
        cout << ans[i] << ' ';
    cout << '\n';
}

void solve(void)
{
    int n, m;
    cin >> n >> m;
    V<BS> mat;
    Encoder enc{n, m};
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            mat.push_back(enc.bs(i, j));
    // return dbg_mat(mat, n * m);
    auto ansbs = gauss(move(mat));
    V<V<bool>> ans(n, V<bool>(m));
    Decoder dec{n, m};
    for (int idx = 0; idx < n * m; ++idx)
    {
        auto [i, j] = dec(idx);
        ans[i][j] = ansbs[idx];
    }
    // return dbg_ans(ansbs);
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
            cout << ans[i][j] << ' ';
        cout << '\n';
    }
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    solve();
}