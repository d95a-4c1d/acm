#include <iostream>
using namespace std;

int main(void)
{
    int m;
    cin >> m;

    for (int i = 1; i <= 1000; ++i)
    {
        int s = (i * m) % 3;
        if (s == 0)
            cout << "GM" << endl;
        if (s == 1)
            cout << "FX" << endl;
        if (s == 2)
            cout << "TH" << endl;
    }
}


