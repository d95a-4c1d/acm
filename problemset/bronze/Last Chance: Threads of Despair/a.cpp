#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
using namespace std;

#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()

template <typename T>
using V = vector<T>;

struct Game
{
    stack<int, vector<int>> h, g;
    int expd; // explotion damage
    int atkd; // attacking damage

    void attack(int &a)
    {
        --a, ++atkd;
    }

    void explode(auto &stk)
    {
        ++expd, stk.pop();
    }

    bool run(void)
    {
        while (!g.empty())
        {
            if (!h.empty() && h.top() <= expd)
            {
                explode(h);
                continue;
            }
            if (g.top() <= expd)
            {
                explode(g);
                continue;
            }
            int need = g.top() - expd;
            if (need > atkd)
                return false;
            atkd -= need;
            explode(g);
        }
        return true;
    }

    Game(vector<int> h_, vector<int> g_) : expd(0), atkd(0)
    {
        sort(all(h_), greater<>());
        sort(all(g_), greater<>());
        if (h_.back() == 1)
            attack(h_.back());
        for (int &a : h_)
            if (a > 1)
                attack(a);
        h = stack<int, vector<int>>(move(h_));
        g = stack<int, vector<int>>(move(g_));
    }
};

void solve(void)
{
    int n, m;
    cin >> n >> m;
    V<int> h(n), g(m);
    for (int &it : h)
        cin >> it;
    for (int &it : g)
        cin >> it;
    Game game(move(h), move(g));
    cout << (game.run() ? "Yes" : "No") << '\n';
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
        solve();
}