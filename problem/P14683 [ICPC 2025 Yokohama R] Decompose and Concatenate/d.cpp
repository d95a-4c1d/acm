#include <iostream>
using namespace std;

int main(void)
{
    int n, i = 1;
    cin >> n;
    while (n != 1)
    {
        n = n / 2;
        ++i;
    }
    cout << i;
}