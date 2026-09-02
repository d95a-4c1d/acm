#include <iostream>
#include <string>
using namespace std;

int main(void)
{
    int T;
    cin >> T;
    while (T--)
    {
        string s1, s2;
        cin >> s1 >> s2;
        if (s1.length() > s2.length())
            swap(s1, s2);
        for (int i = 0; i < s2.length(); ++i)
            if (i >= s1.length() || s1[i] != s2[i])
            {
                if (s1.length() == s2.length())
                    s1[i] = s2[i];
                else
                    s1.insert(i, 1, s2[i]);
                break;
            }
        
        cout << (s1 == s2 ? "similar" : "not similar") << endl;
    }
}