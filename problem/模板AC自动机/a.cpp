#include <iostream>
#include <cstring>
#include <string>
#include <queue>

int f(char c)
{
    if('0' <= c && c <= '9') return c - '0';
    if('A' <= c && c <= 'Z') return c - 'A' + 10;
    else return c - 'a' + 10 + 26;
}
struct node
{
    node *nxt[62];
    node *fail;
    int count;
    bool exit;
    node(void)
    {
        for(auto &i : nxt) i = nullptr;
        count = 0;
        exit = false;
    }
    ~node(void)
    {
        for(auto &i : nxt) delete i;
    }
    void insert(std::string &s, int i)
    {
        if(i == s.length()) return exit = true, void();
        int c = f(s[i]);
        if(nxt[c] == nullptr) nxt[c] = new node();
        nxt[c]->insert(s, i+1);
    }
    void build(void)
    {
        std::queue<node*> q;
        q.push(this);
        fail = this;
        while(!q.empty())
        {
            node *curr = q.front();
            q.pop();
            for(auto i : curr->nxt)
            {
                if(i != nullptr)
                {
                    while()
                }
            }
        }
    }
    int find(std::string &s, int i)
    {
        if(i == s.length()) return count;
        int c = f(s[i]);
        if(!nxt[c]) return 0;
        return nxt[c]->find(s, i+1);
    }
};

int main(void)
{
    int T;
    std::cin >> T;
    while(T--)
    {
        node trie;
        int n, q;
        std::cin>>n>>q;
        for(int i = 1; i <= n; i++)
        {
            std::string s;
            std::cin >> s;
            trie.insert(s, 0);
        }
        for(int i = 1; i <= q; i++)
        {
            std::string t;
            std::cin >> t;
            std::cout << trie.find(t, 0) << "\n";
        }
    }
    return 0;
}