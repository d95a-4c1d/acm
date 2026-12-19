#include <iostream>
#include <string>
#include <vector>
using namespace std;

template <typename T>
using V = vector<T>;

template <typename T1, typename T2>
using P = pair<T1, T2>;

#define sz(x) (int)x.size()

struct Checker
{
    V<int> nxtl, nxtr;
    bool first_is_R, last_is_L;
    Checker(const string &s) :
        nxtl(sz(s) + 1), nxtr(sz(s) + 1),
        first_is_R(s.front() == 'R'), last_is_L(s.back() == 'L')
    {
        int lastr = -1, lastl = -1;
        for (int i = sz(s);; --i)
        {
            nxtr[i] = lastr, nxtl[i] = lastl;
            if (i == 0)
                break;
            if (s[i - 1] == 'L')
                lastl = i;
            else
                lastr = i;
        }
    }
    bool operator()(const string &t)
    {
        if (t.front() == 'R' && !first_is_R)
            return false;
        if (t.back() == 'L' && !last_is_L)
            return false;
            
        int p = 0;
        for (int i = 0; i < sz(t); ++i)
        {
            if (t[i] == 'L')
                p = nxtl[p];
            else
                p = nxtr[p];
            if (p == -1)
                return false;
        }
        return true;
    }
};

void solve()
{
    string s;
    cin >> s;
    Checker check{s};

    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        string t;
        cin >> t;
        // cout << "t: " << t << '\n';
        cout << (check(t) ? "YES" : "NO") << '\n';
    }
}

int main(void)
{
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
        solve();
}