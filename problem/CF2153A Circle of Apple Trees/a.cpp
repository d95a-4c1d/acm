#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        vector<int> b(n);
        for (int &it : b)
            cin >> it;
        sort(b.begin(), b.end());
        auto new_end = unique(b.begin(), b.end());
        cout << new_end - b.begin() << '\n';
    }
}