#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    vector<int> v(n);
    vector<bool> ok(n); // ok[i]: v[i]是否能表示成另外两个数之和, vector 默认清零
    for (int i = 0 ; i < n; ++i)
        cin >> v[i];

    for (int i = 0 ; i < n; ++i)
        for (int j = 0; j < n; ++j)
            for (int k = 0; k < n; ++k)
                if (i != j && i != k && j != k && v[i] == v[j] + v[k])
                    ok[i] = true;

    int cnt = 0;
    for (int i = 0; i < n; ++i)
        if (ok[i] == true)
            ++cnt;
    cout << cnt << endl;
}