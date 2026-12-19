#include <iostream>
#include <vector>
using namespace std;

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int T;
    cin >> T;

    while (T--)
    {
        vector<int> a(6), b(6);
        for (int &it : a)
            cin >> it;
        for (int &it : b)
            cin >> it;
        int x, y, cnt = 0;
        cin >> x >> y;

        for (int it : a)
            if (it == y)
                ++cnt;
        for (int it : b)
            if (it == y)
                ++cnt;
        
        cout << (cnt < x ? "win\n" : "lose\n");
    }
}