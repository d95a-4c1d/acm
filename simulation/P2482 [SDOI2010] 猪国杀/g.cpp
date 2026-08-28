#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;

map<string, int> cnt;

int main(void)
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        string x;
        cin >> x;
        for (char &c : x)
            if (c < 'a')
                c = c - 'A' + 'a';
        ++cnt[x];
    }

    string maxx;
    int maxcnt = 0;

    for (auto it = cnt.begin(); it != cnt.end(); ++it)
        if (it->second > maxcnt)
            maxx = it->first,
            maxcnt = it->second;
    
    cout << maxx << endl;
}