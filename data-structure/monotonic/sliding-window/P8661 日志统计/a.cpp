#include <iostream>
#include <list>
#include <vector>
#include <utility>
#include <algorithm>
using namespace std;

list<int> q[(int)1e5 + 1];
bool hot[(int)1e5 + 1];

int main(void)
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    
    int N, D, K;
    cin >> N >> D >> K;

    vector<pair<int, int>> log(N);
    for (auto &[ts, id] : log)
        cin >> ts >> id;
    
    sort(log.begin(), log.end());
    
    for (auto [ts, id] : log)
    {
        q[id].push_back(ts);
        
        while (ts - q[id].front() >= D)
            q[id].pop_front();
        
        if (q[id].size() >= K)
            hot[id] = true;
    }

    for (int i = 0; i <= 1e5; ++i)
        if (hot[i])
            cout << i << '\n';
    
    return 0;
}