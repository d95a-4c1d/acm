#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        int cnt = 0;
        for (int j = 0; j < i; ++j)
            if (a[j] < a[i])
                ++cnt;
        cout << cnt << ' ';
    }
}