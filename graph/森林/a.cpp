#include <cstdio>
#include <vector>
#include <utility>
#include <algorithm>
#include <functional>
using namespace std;

struct nd;
nd *newnd(void);

struct nd
{
    nd *ls = nullptr, *rs = nullptr;
    int l = 0, r = 0, sum = 0;
};

struct ver
{
    int val;
    vector<const ver&> e, fa;
    vector<const nd&> rt;
    void ln(const ver &v)
    {
        e.push_back(v);
    }
};