#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;
using ll = long long;

const ll M = 1e9 + 9;
const ll B = 131;
const int MAXN = 2e6 + 5;

namespace trie
{
    struct nd
    {
        bool *palin;
        int size;
        nd* nxt[26];
    } pool[MAXN], *tot = pool, *root = pool;
    #define newnd() (++tot)

    void insert(string s)
    {
        static bool curr[MAXN], *top = curr;
        nd *m = root;
        ll sum = 0, dsum = 0, tmp = 1;
        for(char ch : s)
        {
            ll x = ch - 'a';
            if(!m->nxt[x]) m->nxt[x] = newnd();
            m = m->nxt[x];
            sum = (sum * B + x) % M;
            dsum = (dsum + tmp * x % M) % M;
            tmp = tmp * B % M;
            *top++ = sum == dsum;
        }
        m->size = top - curr;
        m->palin = new bool[m->size];
        memcpy(m->palin, curr, sizeof(bool) * m->size);
    }

    int stk[MAXN], *top = stk;
    int dfs(nd *m = root)
    {
        int ans = 0, len = m->size;
        if(len)
        {
            for(int *i = stk; i < top; ++i)
                ans += 2 * m->palin[len - *i - 1];
            *top++ = len;
        }
        for(nd *v : m->nxt) if(v) ans += dfs(v);
        if(len) --top;
        return ans;
    }
    // vector<int> stk;
    // int dfs(nd *m = root)
    // {
    //     int ans = 0, len = m->size;
    //     if(len)
    //     {
    //         for(int i : stk)
    //             ans += 2 * m->palin[len - i - 1];
    //         stk.push_back(len);
    //     }
    //     for(nd *v : m->nxt) if(v) ans += dfs(v);
    //     if(len) stk.pop_back();
    //     return ans;
    // }
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int n, _;
    cin >> n;
    string buf;
    rep(i, 1, n)
    {
        cin >> _ >> buf;
        trie::insert(buf);
    }
    return cout << trie::dfs() + n, 0;
}