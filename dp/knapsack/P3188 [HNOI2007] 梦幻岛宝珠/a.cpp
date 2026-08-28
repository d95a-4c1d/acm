#include <iostream>
#include <vector>
#include <map>
using namespace std;

void trsf(int &a, const int &b)
{
    a = max(a, b);
}

int main(void)
{
    int n, W;
    while (cin >> n >> W, n != -1)
    {
        map<int, int> ping, pong;
        for (int i = 1; i <= n; ++i)
        {
            int w, v;
            cin >> w >> v;
            if (w > W)
                continue;
            
            trsf(ping[w], v);
            for (auto [key, val] : pong)
                if (key + w <= W)
                    trsf(ping[key + w], val + v);

            swap(ping, pong);
            ping = pong;
        }

        int best = 0;
        for (auto [key, val] : pong)
b