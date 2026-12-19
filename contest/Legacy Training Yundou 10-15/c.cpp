#include <iostream>
#include <utility>
#include <bitset>
#include <vector>
#include <string>
#define rep(i, l, r) for(int i = l, i##e = r; i <= i##e; ++i)
using namespace std;
typedef bitset<32> bs;
typedef vector<bs> mat;
const int INF = 0x3f3f3f3f;

pair<mat, int> sdp(const bs &s, mat m, int len)
{
    bs mask((1 << len) - 1);
    m[0] ^= (s << 1) ^ s ^ (s >> 1);
    m[0] &= mask;
    if(m.size() > 1) m[1] ^= s;
    mat op;
    op.push_back(s);
    int cnt = s.count();
    for(auto it = m.begin(); it+1 != m.end(); ++it)
    {
        op.push_back(*it), cnt += it->count();
        *(it+1) ^= (*it << 1) ^ *it ^ (*it >> 1);
        *(it+1) &= mask;
        if(it+2 != m.end()) *(it+2) ^= (*it);
    }
    return {op, m.back().any() ? INF : cnt};
}


int main(void)
{
    int n, m, q;
    cin >> n >> m >> q;
    bs pre, todo, op;
    while(q--)
    {
        string str;
        mat in, out;
        int minn = INF;
        rep(i, 1, n) in.push_back(bs((cin >> str, str)));
        rep(s, 0, (1 << m) - 1)
        {
            auto it = sdp(bs(s), in, m);
            if(it.second < minn)
                out = it.first, minn = it.second;
        }
        for(auto i : out)
            cout << i.to_string().substr(32-m, m) << endl;
    }
    return 0;
}