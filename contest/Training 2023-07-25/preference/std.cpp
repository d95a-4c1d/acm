#include <iostream>

using namespace std;

int main(void)
{
    int e1, e2, e3, e4, e5;
    cin >> e1 >> e2 >> e3 >> e4 >> e5;

    int x;
    cin >> x;

    int p1 = x % 2 == 1;
    int p2 = x >= 10 && x % 10 != 0;
    int p3 = x != 114514;
    int p4 = x % 16 < 3;
    int p5 = x > x;

    if (
        (p1 || !e1) &&
        (p2 || !e2) &&
        (p3 || !e3) &&
        (p4 || !e4) &&
        (p5 || !e5)
    )
        cout << "awa";
    else
        cout << "qwq";

    return 0;
}

