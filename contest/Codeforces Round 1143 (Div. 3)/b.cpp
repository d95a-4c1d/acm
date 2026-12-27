#include <iostream>
#include <algorithm>
#include <bitset>
#include <vector>
#include <cassert>

const size_t M = 128;

using BS = std::bitset<M>;
using Str = std::string;
template <typename T>
using Vec = std::vector<T>;

BS make_bs(const Str &s)
{
    BS bs;
    for (size_t i = 0; i < s.size(); ++i)
        bs.set(i, s[i] == '#');
    return bs;
}

int main(void)
{
    using std::cin, std::cout;
    cin.tie(nullptr)->sync_with_stdio(false);

    int T;
    cin >> T;
    while (T--)
    {
        int n, m;
        cin >> n >> m;
        Vec<BS> bss;
        bool fail = false;
        for (int i = 0; i < n; ++i)
        {
            Str s;
            cin >> s;
            assert((int)s.size() == m);
            bss.emplace_back(make_bs(s));
            // cout << bss.back() << '\n';
            for (int j = 0; j < i; ++j)
            {
                auto u = bss[i] | bss[j];
                if (u != bss[i] && u != bss[j])
                    fail = true;
            }
        }

        cout << (fail ? "NO\n" : "YES\n");
        continue;
    }
}