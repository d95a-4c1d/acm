#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main(void)
{
    string s;
    cin >> s;
    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    if (s.size() > 10)
        return cout << "yyw\n", 0;
    cout << s.size() << '\n';
    for (int i = 0; i < s.size(); ++i)
        cout << s[i] << ' ';
    cout << '\n';
}