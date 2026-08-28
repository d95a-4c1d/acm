#include <algorithm>
#include <iostream>
#include <vector>
#include <functional>
using namespace std;

int main(void)
{
    vector<int> v = {1, 1, 4, 5, 1, 4};

    sort(v.begin(), v.end());
    for (int it : v)
        cout << it << ' ';
    cout << endl;

    sort(v.begin(), v.end(), greater<>());
    for (int it : v)
        cout << it << ' ';
    cout << endl;
}