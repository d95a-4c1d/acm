#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

struct re
{
    int l, r;
    int one, zero;
};

vector<re> make_re(const vector<int> s, const vector<int> t)
{
    vector<re> ans;
    
    int l = 0, r = 0;
    while (r < s.size())
    {
        while (t[r] != 0)
            ;
    }
}

int main(void)
{
    int n;
    scanf("%d", &n);
    vector<int> s1(n), s2(n), t1(n), t2(n);
    vector<re> r1, r2;
}