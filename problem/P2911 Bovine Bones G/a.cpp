#include <iostream>
using namespace std;

int a[81]; // a[i] 表示和为 i 的情况有多少种

int main(void)
{
    int S1, S2, S3;
    cin >> S1 >> S2 >> S3;

    for (int i = 1; i <= S1; ++i)
        for (int j = 1; j <= S2; ++j)
            for (int k = 1; k <= S3; ++k)
                ++a[i + j + k];
    
    int maxx = 0, maxi = 0;
    for (int i = 3; i <= S1 + S2 + S3; ++i)
        if (a[i] > maxx)
            maxx = a[i], maxi = i;
            
    cout << maxi;
}