#include <vector>
#include <string>
#include <array>
using namespace std;
#define sz(x) (int)x.size()

struct Trie
{
    int tot;
    vector<int> fa;
    vector<array<int, 26>> nxt;

    Trie() : tot(1), fa(1, -1), nxt(1, {0}) {}

    int insert(const string &s)
    {
        int o = 0;
        for (int dep = 0; dep < sz(s); ++dep)
        {
            char c = s[dep] - 'a';
            if (!nxt[o][c])
            {
                fa.push_back(o);
                nxt.push_back({0});
                nxt[o][c] = tot++;
            }
            o = nxt[o][c];
        }
        return o;
    }
};

pair<vector<int>, vector<int>> make_trie(vector<string> vs)
{
    vector<int> leaf(vs.size());
    Trie trie;
    for (int i = 0; i < vs.size(); ++i)
        leaf[i] = trie.insert(vs[i]);
    return {leaf, trie.fa};
}