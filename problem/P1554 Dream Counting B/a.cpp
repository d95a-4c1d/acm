#include <iostream>
#include <vector>
using namespace std;

int cnt[10]; // cnt[i]表示i出现的次数

int main(void)
{
    int M, N;
    cin >> M >> N;
    for (int i = M; i <= N; ++i)
    {
        int x = i;
        while (x != 0)
        {
            cnt[x % 10]++;
            x /= 10;
        }
    }
    for (int i = 0; i < 10; ++i)
        cout << cnt[i] << ' ';
}