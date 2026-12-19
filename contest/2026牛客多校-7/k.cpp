#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <map>
#include <algorithm>
#include <sstream>
using namespace std;

// #define DEBUG

string f(string s, int d)
{
    istringstream sin;
    ostringstream sout;
    sin.str(s);
    for (string tmp; sin >> tmp; --d)
    {
        if (d > 0)
            sout << tmp;
        else
            sout << tmp[0];
    }
    return sout.str();
}

struct re
{
    int id = 0, d = 0;
    string s, t;
    void expand(void) { t = f(s, ++d); }
    bool friend operator<(const re &lhs, const re &rhs)
    {
        return lhs.t < rhs.t;
    }
};

int main(void)
{
    int n;
    cin >> n;
    vector<re> vs(n);
    string trash;
    getline(cin, trash);
    for (int i = 0; i < n; ++i)
    {
        getline(cin, vs[i].s);
        vs[i].id = i + 1;
        vs[i].d = -1, vs[i].expand();
    }
#ifdef DEBUG
    for (int i = 0; i < n; ++i)
        cout << vs[i].s << '$';
    cout << "\n\n";
#endif

    sort(vs.begin(), vs.end());

    multiset<re> mst;
    mst.insert(vs.begin(), vs.end());
    vector<re> todo;
    do
    {
        set<re> st;
        todo.clear();
        st.insert(mst.begin(), mst.end());
        for (const re &r : st)
            if (mst.count(r) > 1)
                todo.push_back(r);
        for (const re &r : todo)
        {
            auto [be, ed] = mst.equal_range(r);
            vector<re> tmp(be, ed);
            for (re &r : tmp)
                r.expand();
            mst.erase(be, ed);
            mst.insert(tmp.begin(), tmp.end());
        }

#ifdef DEBUG
        for (re &r : todo)
            cout << r.t << '$';
        cout << "count(N):" << mst.count(re{0, 0, "N", "N"});
        cout << '\n';
#endif
    } while (!todo.empty());
    vector<re> ans(mst.begin(), mst.end());
    sort(ans.begin(), ans.end(), [](auto a, auto b)
         { return a.id < b.id; });
    for (re &r : ans)
        cout << r.t << '\n';
}