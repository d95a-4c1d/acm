#include <cstdio>
#include <cctype>
#include <vector>
#include <array>
#include <string>
#include <numeric>
#include <cstring>
#include <queue>
#include <algorithm>
using namespace std;

namespace SAM
{
    const int MAXN = 3 * (1e6 + 5);

    template <class T, int sz>
    struct seq : array<T, sz>
    {
        T &operator()(int idx) { return this->operator[](idx); }
        auto &operator()(int i, int j) { return this->operator[](i)[j]; }
    };

    int lst = 1, tot = 1;
    seq<int, MAXN> fa, len, sz;
    seq<seq<int, 26>, MAXN> tr;

    int copy(int y)
    {
        int x = ++tot;
        fa(x) = fa(y);
        len(x) = len(y);
        tr(x) = tr(y);
        return x;
    }

    void push(char c)
    {
        int p = lst, np = ++tot;
        len(np) = len(p) + 1, sz(np) = 1;
        while (p && !tr(p, c))
            tr(p, c) = np, p = fa(p);
        if (!p)
            fa(np) = 1;
        else
        {
            int q = tr(p, c);
            if (len(q) == len(p) + 1)
                fa(np) = q;
            else
            {
                int nq = copy(q);
                len(nq) = len(p) + 1;
                fa(q) = fa(np) = nq;
                while (p && tr(p, c) == q)
                    tr(p, c) = nq, p = fa(p);
            }
        }
        lst = np;
    }

    int main(void)
    {
        int ch = getchar();
        while (isalpha(ch))
            push(ch - 'a'), ch = getchar();
        vector<int> nd(tot + 1);
        iota(nd.begin(), nd.end(), 0);
        sort(nd.begin(), nd.end(),
             [](int a, int b)
             {
                 return len(a) > len(b);
             });
        for (int p : nd)
            sz(fa(p)) += sz(p);
        long long ans = 0;
        for (int p : nd)
            if (sz(p) > 1)
                ans = max(ans, 1ll * len(p) * sz(p));
        return printf("%lld\n", ans), 0;
    }
}

vector<int> z_function(string s)
{
    int n = (int)s.length();
    vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; ++i)
    {
        if (i <= r && z[i - l] < r - i + 1)
        {
            z[i] = z[i - l];
        }
        else
        {
            z[i] = max(0, r - i + 1);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]])
                ++z[i];
        }
        if (i + z[i] - 1 > r)
            l = i, r = i + z[i] - 1;
    }
    return z;
}

struct trie
{
    int nex[100000][26], cnt;
    bool exist[100000]; // 该结点结尾的字符串是否存在

    void insert(char *s, int l)
    { // 插入字符串
        int p = 0;
        for (int i = 0; i < l; i++)
        {
            int c = s[i] - 'a';
            if (!nex[p][c])
                nex[p][c] = ++cnt; // 如果没有，就添加结点
            p = nex[p][c];
        }
        exist[p] = true;
    }

    bool find(char *s, int l)
    { // 查找字符串
        int p = 0;
        for (int i = 0; i < l; i++)
        {
            int c = s[i] - 'a';
            if (!nex[p][c])
                return 0;
            p = nex[p][c];
        }
        return exist[p];
    }
};

namespace AC
{
    const int maxn = 2000001;
    using namespace std;
    char s[maxn], T[maxn];
    int n, cnt, vis[200051], ans, in[maxn], Map[maxn];
    struct kkk
    {
        int son[26], fail, flag, ans;
        void clear() { memset(son, 0, sizeof(son)), fail = flag = ans = 0; }
    } trie[maxn];
    queue<int> q;
    void insert(char *s, int num)
    {
        int u = 1, len = strlen(s);
        for (int i = 0; i < len; i++)
        {
            int v = s[i] - 'a';
            if (!trie[u].son[v])
                trie[u].son[v] = ++cnt;
            u = trie[u].son[v];
        }
        if (!trie[u].flag)
            trie[u].flag = num;
        Map[num] = trie[u].flag;
    }
    void getFail()
    {
        for (int i = 0; i < 26; i++)
            trie[0].son[i] = 1;
        q.push(1);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            int Fail = trie[u].fail;
            for (int i = 0; i < 26; i++)
            {
                int v = trie[u].son[i];
                if (!v)
                {
                    trie[u].son[i] = trie[Fail].son[i];
                    continue;
                }
                trie[v].fail = trie[Fail].son[i];
                in[trie[v].fail]++;
                q.push(v);
            }
        }
    }
    void topu()
    {
        for (int i = 1; i <= cnt; i++)
            if (in[i] == 0)
                q.push(i);
        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            vis[trie[u].flag] = trie[u].ans;
            int v = trie[u].fail;
            in[v]--;
            trie[v].ans += trie[u].ans;
            if (in[v] == 0)
                q.push(v);
        }
    }
    void query(char *s)
    {
        int u = 1, len = strlen(s);
        for (int i = 0; i < len; i++)
            u = trie[u].son[s[i] - 'a'], trie[u].ans++;
    }
    int fakemain()
    {
        scanf("%d", &n);
        cnt = 1;
        for (int i = 1; i <= n; i++)
        {
            scanf("%s", s);
            insert(s, i);
        }
        getFail();
        scanf("%s", T);
        query(T);
        topu();
        for (int i = 1; i <= n; i++)
            printf("%d\n", vis[Map[i]]);
        return 0;
    }
}

namespace manacher
{
    vector<int> d1(const string &s)
    {
        int n = s.size();
        vector<int> res(n);
        for (int i = 0, l = 0, r = -1; i < n; i++)
        {
            int k = (i > r) ? 1 : min(res[l + r - i], r - i + 1);
            while (0 <= i - k && i + k < n && s[i - k] == s[i + k])
            {
                k++;
            }
            res[i] = k--;
            if (i + k > r)
            {
                l = i - k;
                r = i + k;
            }
        }
        return res;
    }

    vector<int> d2(const string &s)
    {
        int n = s.size();
        vector<int> res(n);
        for (int i = 0, l = 0, r = -1; i < n; i++)
        {
            int k = (i > r) ? 0 : min(res[l + r - i + 1], r - i + 1);
            while (0 <= i - k - 1 && i + k < n && s[i - k - 1] == s[i + k])
            {
                k++;
            }
            res[i] = k--;
            if (i + k > r)
            {
                l = i - k - 1;
                r = i + k;
            }
        }
    }
}