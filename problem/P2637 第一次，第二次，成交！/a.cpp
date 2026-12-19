#include <iostream>
#include <algorithm>
#include <functional>
#include <vector>
using namespace std;

int main(void)
{
    int n, m;
    cin >> n >> m;

    vector<int> p(m + 1);
    for (int i = 1; i <= m; i++)
    {
        cin >> p[i];
    }

    sort(p.begin() + 1, p.end(), greater<>());

    int maxx = 0, maxval = 0;
    for (int i = 1; i <= min(n, m); ++i)
    {
        int curr = p[i] * i;
        if (curr >= maxx)
            maxx = curr, maxval = p[i];
    }

    cout << maxval << ' ' << maxx << endl;
    return 0;
}