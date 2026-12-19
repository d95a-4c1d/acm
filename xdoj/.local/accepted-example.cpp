#include <algorithm>
#include <iostream>
using namespace std;

int main(void)
{
    int buf[3];
    int &a = buf[0];
    int &b = buf[1];
    int &c = buf[2];
    cin >> a >> b >> c;
    sort(buf, buf + 3);
    if (a * a + b * b == c * c)
        cout << a * b << '\n';
    else
        cout << "no" << '\n';
}