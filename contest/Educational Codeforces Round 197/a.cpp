#include <iostream>
#include <string>
#include <set>

int main(void)
{
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        std::string s;
        cin >> s;
        std::set<std::string> st;
        for (int i = 1; i < s.size(); ++i)
            if (s[i] == s[i - 1])
                st.insert(s.substr(0, i) + s.substr(i + 1));
        cout << st.size() << '\n';
    }
}