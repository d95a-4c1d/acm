#include <iostream>
#include <algorithm>
#include <queue>
#define int long long
using namespace std;

struct Submit
{
    int a, b, c, id, ans;
    friend bool operator < (const Submit &lhs, const Submit &rhs)
    {
        return lhs.b < rhs.b;
    }

    friend bool operator > (const Submit &lhs, const Submit &rhs)
    {
        if (!(lhs < rhs) && !(rhs < lhs))
            return false;
        return !(lhs < rhs);
    }
};

struct Team
{
    vector<Submit> status;

    friend bool operator < (const Team &a, const Team &b)
    {
        if (b.status.empty())
            return true;
        if (a.status.empty())
            return false;
        return a.status.back().b < b.status.back().b;
    }

    friend bool operator > (const Team &a, const Team &b)
    {
        if (!(a < b) && !(b < a))
            return false;
        return !(a < b);
    }
};

struct Event
{
    Team t;
    int time;

    friend bool operator < (const Event &a, const Event &b)
    {
        return a.time < b.time;
    }

    friend bool operator > (const Event &a, const Event &b)
    {
        if (!(a < b) && !(b < a))
            return false;
        return !(a < b);
    }
};

signed main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        int n, m, k;
        cin >> n >> m >> k;
        vector<Submit> submits(m + 1);
        priority_queue<Team, vector<Team>, greater<>> waitings;
        priority_queue<Event, vector<Event>, greater<>> bus;
        vector<Team> teams(n + 1);
        for (int i = 1; i <= m; ++i)
        {
            auto &[a, b, c, id, _] = submits[i];
            cin >> a >> b >> c, id = i;
            teams[a].status.push_back(submits[i]);
        }

        for (int i = 1; i <= n; ++i)
        {
            if (teams[i].status.empty())
                continue;
            sort(teams[i].status.begin(), teams[i].status.end(), greater<>());
            waitings.push(move(teams[i]));
        }

        teams.clear();

        int alive = k, now = 1;
        while (!waitings.empty() || !bus.empty())
        {
            if (alive > 0 && !waitings.empty())
            {
                Team t = move(const_cast<Team&>(waitings.top()));
                waitings.pop();
                if (t.status.empty())
                    continue;
                auto [a, b, c, id, _] = t.status.back();
                t.status.pop_back();
                now = max(now, b);
                --alive;
                submits[id].ans = now;
                // cout << a << ' ' << b << ' ' << c << ' ' << id << ' ' << now << '\n';
                bus.push(Event{t, now + c});
            }
            else
            {
                Event ev = move(const_cast<Event&>(bus.top()));
                bus.pop();
                now = ev.time;
                waitings.push(move(ev.t));
                ++alive;
            }
        }
        for (int i = 1; i <= m; ++i)
        {
            cout << submits[i].ans << ' ';
        }
        cout << '\n';
    }
}