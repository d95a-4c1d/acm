#include <cstdio>
#include <string>
#include <vector>
using namespace std;

struct re
{
    vector<bool> v;
    size_t cnt;

    void forward(void)
    {
        v[cnt] = 1 - v[cnt];
        cnt += 2 * v[cnt] - 1;
    }

    void show(void)
    {
        for (int i = 1; i < v.size(); ++i)
        {
            int tmp = v[i];
            printf("%d", tmp);
        }
        printf("\n");
    }

    re(const string &s) : v(s.size() + 1), cnt(0)
    {
        for (int i = 0; i < s.size(); ++i)
            cnt += v[i + 1] = s[i] == 'T';
    }
};

int main(void)
{
    re r("HTHTHHHHHHHTHHHHT");

    while (r.cnt != 0)
    {
        r.show();
        r.forward();
    }
}