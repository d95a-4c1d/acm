#include <iostream>
#include <vector>
#include <utility>
#include <optional>
#include <list>
#include <variant>
#include <queue>
#include <algorithm>
using namespace std;

using Diag = pair<bool, bool>;
using ll = long long;

struct re
{
    int btm, top;
    Diag diag;
    int size(void) { return top - btm + 1; }
};

pair<ll, optional<re>> make_merge(ll now, re lhs, re rhs)
{
    if (lhs.top + 1 != rhs.btm && rhs.top + 1 != lhs.btm)
        return {0, nullopt};

    Diag diag = make_pair(false, false);
    if (lhs.top > rhs.top && !(lhs.diag.first && rhs.diag.first))
        return make_pair(0, nullopt);
    else
        diag.first = true;
    if (lhs.top < rhs.top && !(lhs.diag.second && rhs.diag.second))
        return make_pair(0, nullopt);
    else
        diag.second = true;

    return {
        now + lhs.size() + rhs.size() - 1,
        re{
            min(lhs.btm, rhs.btm),
            max(lhs.top, rhs.top),
            diag}};
}

using Iter = list<re>::iterator;

struct Event
{
    ll time;
    Iter it;
    optional<re> r;

    friend bool operator < (Event lhs, Event rhs)
    {
        return lhs.time > rhs.time;
    }
};


struct Visitor
{
    list<re> &lst;

    void operator()(Event ev)
    {
        if (ev.r)
            lst.insert(lst.erase(ev.it, next(ev.it, 2)), *ev.r);
    }
};

ll solve(list<re> lst)
{
    ll time = 0;
    priority_queue<Event> q;
    for (auto it = lst.begin(); it != lst.end(); ++it)
    {
        q.push(Event{0, it, *it});
    }
}