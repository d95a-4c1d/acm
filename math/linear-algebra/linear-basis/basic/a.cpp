#include <cstdio>
#include <algorithm>
#include <bitset>
#include <vector>
#include <numeric>
using namespace std;
typedef unsigned long long ull;
typedef bitset<64> vec;

struct base
{
    vector<ull> v;
    void ins(ull x)
    {
        for (ull &i : v) x = min(x, x ^ i);
        for (ull &i : v) i = min(i, i ^ x);
        if (x) v.push_back(x);
    }
    ull getmax(void)
    {
        return accumulate(v.begin(), v.end(), 0ull, bit_xor<>());
    }
};


int main(void)
{
    int n;
    scanf("%d", &n);
    base b;
    while (n--)
    {
        ull x;
        scanf("%llu", &x);
        b.ins(x);
    }
    return printf("%llu", b.getmax()), 0;
}