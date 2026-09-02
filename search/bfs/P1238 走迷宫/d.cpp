#include <iostream>
using namespace std;

const int MAXN = 1000000 + 5;
int a[MAXN];

int main(void)
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = n; 1 <= i; --i)
        cout << a[i];
}