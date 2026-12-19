#include <iostream>
#include <vector>
#include <deque>
#include <queue>
#include <algorithm>
using namespace std;

#define all(x) x.begin(), x.end()
#define sz(x) (int)x.size()

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

struct Vert
{
    int fa, nxt, c, len, pos;
};

struct V_VertCmp
{
    const V<Vert> &s;
    V_VertCmp(const V<Vert> &s_) : s(s_) {}
    bool operator()(int a, int b)
    {
        if (s[a].c != s[b].c)
            return s[a].c > s[b].c;
        return s[a].len < s[b].len;
    }
};

class Solution
{
    int n;
    V<int> a;
    void input(void)
    {
        cin >> n;
        a.resize(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
    }

    V<Vert> s;
    void init(void)
    {
        s.resize(2 * n + 1);
        for (int i = 1; i <= 2 * n; ++i)
        {
            int pos = i > n ? i - n : i;
            s[i] = Vert{0, 0, a[pos], 1, i};
        }
    }

    deque<int> q;
    void push(int i)
    {
        while (!q.empty() && s[q.back()].pos >= i + n)
            q.pop_back();
        while (!q.empty() && s[q.front()].c <= s[i].c)
            s[i].len += s[q.front()].len, q.pop_front();
        if (!q.empty())
            s[i].fa = q.front();
        q.push_front(i);
    }

    void make_tree(void)
    {
        q.clear();
        for (int i = 2 * n - 1; i >= 1; --i)
            push(i);
    }

    V<int> ans;
    void find_path(void)
    {
        ans.clear();
        V_VertCmp cmp(s);
        priority_queue<int, V<int>, V_VertCmp> q(cmp);
        V<bool> vis(2 * n + 1);
        V<int> lim(n + 1), h(2 * n + 1);
        for (int i = 1; i <= n; ++i)
            q.push(i);
        for (int i = 1; i <= 2 * n; ++i)
            h[i] = s[i].len;
        while (!q.empty())
        {
            int u = q.top();
            q.pop();
            if (vis[u])
                continue;
            vis[u] = true;
            int p = s[u].fa;
            int m = h[u] - s[u].len + 1;
            if (!lim[m])
                for (int i = m; i <= min(n, h[u]) && !lim[i]; ++i)
                    lim[i] = u;
            else if (cmp(u, lim[m]))
                continue;
            else
                for (int i = m; i <= min(n, h[u]) && !lim[i]; ++i)
                    lim[i] = u;
            if (h[u] >= n || !p)
            {
                ans.clear();
                for (int x = u; x; x = s[x].nxt)
                    for (int i = 1; i <= s[x].len; ++i)
                        ans.push_back(s[x].c);
                reverse(all(ans));
                ans.resize(n);
                break;
            }
            if (!s[p].nxt)
                s[p].nxt = u, q.push(p), h[p] += h[u];
            else if (h[u] > h[s[p].nxt])
                s[p].nxt = u, h[p] = s[p].len + h[u], q.push(p);
        }
    }

    void output(void)
    {
        for (int c : ans)
            cout << c << ' ';
        cout << '\n';
    }

public:
    void run(void)
    {
        input();
        init();
        make_tree();
        find_path();
        output();
    }
} s;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
        s.run();
}
