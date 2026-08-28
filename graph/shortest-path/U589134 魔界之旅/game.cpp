#include <iostream>
#include <random>
#include <cmath>
using namespace std;

void solve(void)
{
    int n, level;
    cin >> n >> level;

    int limit[] = {50, 100, 150};
    if (level == 3)
        for (int i = 0; i < 3; i++)
            limit[i] /= 2;
    else if (level == 1)
        for (int i = 0; i < 3; i++)
            limit[i] * 2;
    
    int perfect = 0, good = 0, far = 0;
    for (int i = 0; i < n; ++i)
    {
        int x;
        cin >> x;
        x = abs(x);

        if (x <= limit[0])
            perfect++;
        else if  (x <= limit[1])
            good++;
        else
            far++;
    }

    double acc = (perfect * 1.0 + good * 0.75 + far * 0.4) / (double)n + perfect * 0.0001;
    printf("%.2lf%%", acc * 100);
}

int main(void)
{
    solve();
}


/*

./game < game0.in > game0.out && 
./game < game1.in > game1.out && 
./game < game2.in > game2.out && 
./game < game3.in > game3.out && 
./game < game4.in > game4.out && 
./game < game5.in > game5.out && 
./game < game6.in > game6.out && 
./game < game7.in > game7.out && 
./game < game8.in > game8.out && 
./game < game9.in > game9.out


*/