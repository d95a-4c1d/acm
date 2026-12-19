#include <iostream>
#include <deque>
using namespace std;

int main(void)
{
    int n;
    cin >> n;
    deque<int> v(n);
    for (int &i : v)
        cin >> i;

    long long ans = 0;
    for (long long i = 1; i <= n; ++i)
    {
        if (v.front() < v.back())
            ans += v.front() * i, v.pop_front();
        else
            ans += v.back() * i, v.pop_back();
    }

    cout << ans << endl;
}