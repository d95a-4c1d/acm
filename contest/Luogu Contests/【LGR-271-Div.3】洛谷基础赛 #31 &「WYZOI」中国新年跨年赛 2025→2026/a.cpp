#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <iostream>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    map<string, long long> f;
    for (int i = 0; i < n; ++i)
    {
        string s;
        int v;
        cin >> s >> v;
        f[s] += v;
    }

    cout << f["Q"] << endl;
}