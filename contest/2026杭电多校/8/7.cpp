#include <iostream>
#include <cstdio>
#include <vector>

using namespace std;
namespace IO
{
    #define SIZE (1 << 20)
    char in[SIZE], out[SIZE], *p1 = in, *p2 = in, *p3 = out;
    #define getchar() (p1 == p2 && (p2 = (p1 = in) + fread(in, 1, SIZE, stdin), p1 == p2) ? EOF : *p1++)
    #define flush() (fwrite(out, 1, p3 - out, stdout), p3 = out)
    #define putchar(ch) (p3 == out + SIZE && flush(), *p3++ = (ch))
    inline char getch()
    {
        return getchar();
    }
    class Flush
    {
    public:
        ~Flush() { flush(); }
    } _;
    template <typename type>
    inline void read(type &x)
    {
        x = 0;
        bool flag(0);
        char ch = getchar();
        while (!isdigit(ch))
            flag ^= ch == '-', ch = getchar();
        while (isdigit(ch))
            x = (x << 1) + (x << 3) + (ch ^ 48), ch = getchar();
        flag ? x = -x : 0;
    }
    template <typename type>
    inline void write(type x, bool flag = 1)
    {
        x < 0 ? x = -x, putchar('-') : 0;
        static short Stack[50], top(0);
        do
            Stack[++top] = x % 10, x /= 10;
        while (x);
        while (top)
            putchar(Stack[top--] | 48);
        flag ? putchar('\n') : putchar(' ');
    }
#undef SIZE
#undef getchar
#undef putchar
#undef flush
}
using namespace IO;

const int MAXN = 50005;
bool passable[MAXN];
int scc[MAXN], cnt;
int mp[MAXN];
vector<int> e[205];
int vis[205], curStamp = 0;
int n, m;

void flood(int u)
{
    int x = u / m, y = u - x * m;
    if (x > 0 && passable[u - m] && scc[u - m] == -1) scc[u - m] = cnt, flood(u - m);
    if (x + 1 < n && passable[u + m] && scc[u + m] == -1) scc[u + m] = cnt, flood(u + m);
    if (y > 0 && passable[u - 1] && scc[u - 1] == -1) scc[u - 1] = cnt, flood(u - 1);
    if (y + 1 < m && passable[u + 1] && scc[u + 1] == -1) scc[u + 1] = cnt, flood(u + 1);
}

bool dfs2(int u, int target)
{
    if (u == target)
        return true;
    vis[u] = curStamp;
    for (int v : e[u])
        if (vis[v] != curStamp && dfs2(v, target))
            return true;
    return false;
}

signed main()
{
    int T;
    read(T);
    while (T--)
    {
        int k, q;
        read(n), read(m), read(k), read(q);
        int N = n * m;
        for (int i = 0; i < n; ++i)
        {
            char ch = getch();
            while (ch != '.' && ch != '#')
                ch = getch();
            for (int j = 0; j < m; ++j)
            {
                passable[i * m + j] = (ch == '.');
                ch = getch();
            }
        }
        for (int i = 0; i < N; ++i)
            scc[i] = -1;
        cnt = 0;
        for (int i = 0; i < N; ++i)
            if (passable[i] && scc[i] == -1)
            {
                scc[i] = cnt;
                flood(i);
                ++cnt;
            }
        for (int i = 0; i < N; ++i)
            mp[i] = -1;
        for (int i = 0; i < 205; ++i)
            e[i].clear();
        int C = 0;
        for (int i = 0; i < k; ++i)
        {
            int x1, y1, x2, y2;
            read(x1), read(y1), read(x2), read(y2);
            int cs = scc[(x1 - 1) * m + (y1 - 1)];
            int ct = scc[(x2 - 1) * m + (y2 - 1)];
            if (mp[cs] == -1)
                mp[cs] = C++;
            if (mp[ct] == -1)
                mp[ct] = C++;
            int a = mp[cs], b = mp[ct];
            if (a != b)
                e[a].push_back(b);
        }
        while (q--)
        {
            int x1, y1, x2, y2;
            read(x1), read(y1), read(x2), read(y2);
            int cs = scc[(x1 - 1) * m + (y1 - 1)];
            int ct = scc[(x2 - 1) * m + (y2 - 1)];
            if (cs == ct)
            {
                write(1);
                continue;
            }
            int a = mp[cs], b = mp[ct];
            if (a < 0)
                write(0);
            else
            {
                ++curStamp;
                write(dfs2(a, b) ? 1 : 0);
            }
        }
    }
    return 0;
}
