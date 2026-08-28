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
        nd *m = root;
        ll sum = 0, dsum = 0, tmp = 1;
        vector<bool> curr;
        for(char ch : s)
        {
            ll x = ch - 'a';
            if(!m->nxt[x]) m->nxt[x] = newnd();
            m = m->nxt[x];
            sum = (sum * B + x) % M;
            dsum = (dsum + tmp * x % M) % M;
            tmp = tmp * B % M;
            curr.push_back(sum == dsum);
        }
        m->size = curr.size();
        m->palin = new bool[m->size];
        copy(curr.begin(), curr.end(), m->palin);
    }

    vector<int> stk;
    int dfs(nd *m = root)
    {
        int ans = 0, len = m->size;
        if(len)
        {
            for(int i : stk)
                ans += 2 * m->palin[len - i - 1];
            stk.push_back(len);
        }
        for(nd *v : m->nxt) if(v) ans += dfs(v);
        if(len) stk.pop_back();
        return ans;
    }
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int n, _; cin >> n;
    string buf;
    rep(i, 1, n)
    {
        cin >> _ >> buf;
        trie::insert(buf);
    }
    return cout << trie::dfs() + n, 0;
}