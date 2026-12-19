#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <bitset>
#include <string>
using namespace std;
typedef unsigned long long ull;

struct base
{
    vector<ull> v;
    base(){v.reserve(64);}
    void ins(ull x)
    {
        for (ull &i : v) x = min(x, x ^ i);
        for (ull &i : v) i = min(i, i ^ x);
        if (x) v.push_back(x);
    }
};

int main(void)
{
    int N, M;
    cin >> N >> M;
    bitset<64> bs;
    base b;
    while(M--)
    {
        string s;
        cin >> s;
        for (int i = 0; i < N; ++i)
            bs[N - i - 1] = s[i] == 'O';
        b.ins(bs.to_ullong());
    }
    cout << (1ull << b.v.size()) % 2008;
    return 0;
}