#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    vector<int> v(8);
    for(int &i : v) cin >> i;
    int ans = 1, cnt = 0;
    for(const int &i : v) if(i >= 41) ++cnt;
    if(cnt >= 4) ans = 3;
    cnt = 0;
    for(const int &i : v) if(i >= 63) ++cnt;
    if(cnt >= 4) ans = 8;
    cnt = 0;
    for(const int &i : v) if(i >= 118) ++cnt;
    if(cnt >= 1) ans = 10;
    return cout << ans << endl, 0;
}