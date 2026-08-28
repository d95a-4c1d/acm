#include <iostream>
using namespace std;

int main(void)
{
    int n, t;
    double v;
    cin >> n >> t >> v;
    if (!(n >= 3 && 3.0 <= v && v <= 9.0))
    {
        cout << "Invalid" << endl;
        return 0;
    }

    if (n == 3 && t > 60 || n > 3 && t > 120)
    {
        cout << "Invalid" << endl;
        return 0;
    }

    cout << "Valid" << endl;
    return 0;
}