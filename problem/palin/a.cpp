#include <iostream>
#include <algorithm>
#include <string>
#include <deque>
#include <vector>
#include <utility>
#define rep(i, l, r) for(int i = l, i##end = r; i < i##end; ++i)
using namespace std;

pair<string, bool> solve1(vector<int> a)
{
    int keyp = 0;
    rep(i, 1, a.size())
        if(a[i] == a[0]) {keyp = i + 1; break;}
    deque<int> lstk(a.begin(), next(a.begin(), keyp));
    deque<int> rstk(a.rbegin(), next(a.rbegin(), a.size() - keyp));
    string ans(a.size(), ' ');
    string::iterator opl = ans.begin();
    string::reverse_iterator opr = ans.rbegin();
    while(true)
        if(lstk.size() >= 2 && lstk.front() == lstk.back())
            lstk.pop_front(), lstk.pop_back(),
            *opl++ = 'L', *opr++ = 'L';
        else if(lstk.size() && rstk.size() && lstk.front() == rstk.back())
            lstk.pop_front(), rstk.pop_back(),
            *opl++ = 'L', *opr++ = 'R';
        else if(lstk.size() && rstk.size() && rstk.front() == lstk.back())
            rstk.pop_front(), lstk.pop_back(),
            *opl++ = 'R', *opr++ = 'L';
        else if(rstk.size() >= 2 && rstk.front() == rstk.back())
            rstk.pop_front(), rstk.pop_back(),
            *opl++ = 'R', *opr++ = 'R';
        else if(lstk.size() || rstk.size()) return make_pair(ans, false);
        else break;
    ans.back() = 'L';
    return make_pair(ans, true);
}

pair<string, bool> solve2(vector<int> a)
{
    int keyp = 0;
    rep(i, 1, a.size())
        if(a[i] == a[0]) {keyp = i + 1; break;}
    deque<int> lstk(a.begin(), next(a.begin(), keyp));
    deque<int> rstk(a.rbegin(), next(a.rbegin(), a.size() - keyp));
    string ans(a.size(), ' ');
    string::iterator opl = ans.begin();
    string::reverse_iterator opr = ans.rbegin();
    while(true)
        if(rstk.size() >= 2 && rstk.front() == rstk.back())
            rstk.pop_front(), rstk.pop_back(),
            *opl++ = 'L', *opr++ = 'L';
        else if(lstk.size() && rstk.size() && rstk.front() == lstk.back())
            rstk.pop_front(), lstk.pop_back(),
            *opl++ = 'L', *opr++ = 'R';
        else if(lstk.size() && rstk.size() && lstk.front() == rstk.back())
            lstk.pop_front(), rstk.pop_back(),
            *opl++ = 'R', *opr++ = 'L';
        else if(lstk.size() >= 2 && lstk.front() == lstk.back())
            lstk.pop_front(), lstk.pop_back(),
            *opl++ = 'R', *opr++ = 'R';
        else if(lstk.size() || rstk.size()) return make_pair(ans, false);
        else break;
    ans.back() = 'L';
    return make_pair(ans, true);
}

int main(void)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    int T;
    cin >> T;
    while(T--)
    {
        int n, tmp;
        vector<int> a;
        cin >> n, n *= 2;
        while(n--)
            cin >> tmp, a.push_back(tmp);
        auto it = solve1(a);
        if(it.second) cout << it.first << '\n';
        else if(reverse(a.begin(), a.end()), (it = solve2(a)).second)
            cout << it.first << '\n';
        else cout << "-1" << '\n';
    }
    return 0;
}