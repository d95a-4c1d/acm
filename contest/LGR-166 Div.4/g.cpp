#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool check(char ch)
{
    for(char c : {'A', 'T', 'C', 'G'})
        if(c == ch) return true;
    return false;
}

int main(void)
{
    int T;
    cin >> T;
    while(T--)
    {
        int n;
        cin >> n;
        string s;
        cin >> s;
        string s_ = s;
        reverse(s_.begin(), s_.end());
        long long ans = 0;
        for(int i = 0; i < (int)s.length(); ++i)
        {
            if(!check(s[i]) || !check(s_[i]))
            {
                ans = 0;
                break;
            }
            if(s[i] == 'A' && s_[i] == 'T') ans += i + 1;
            if(s[i] == 'T' && s_[i] == 'A') ans += i + 1;
            if(s[i] == 'C' && s_[i] == 'G') ans += i + 1;
            if(s[i] == 'G' && s_[i] == 'C') ans += i + 1;
        }
        cout << ans << endl;
    }
}