#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

using sit = string::const_iterator;
int cost(sit sb, sit se, sit tb, sit te)
{
    auto [sm, tm] = mismatch(sb, se, tb, te);
    return (se - sm) + (te - tm);
}

int judge(const string &s1, const string &s2, const string &s3)
{
    int ans = INF;
    for (auto it = s1.begin(); it <= s1.end(); ++it)
    {
        int c = cost(s2.begin(), s2.end(), s1.begin(), it);
        c += cost(s3.begin(), s3.end(), s1.begin(), it);
        c += cost(s1.begin(), s1.end(), s1.begin(), it);
        if (c < ans)
            ans = c;
    }
    return ans;
}

int main(void)
{
    string _, s1, s2, s3;
    cin >> _ >> s1 >> _ >> s2 >> _ >> s3;
    cout << min({judge(s1, s2, s3), judge(s2, s1, s3), judge(s3, s1, s2)});
    return 0;
}