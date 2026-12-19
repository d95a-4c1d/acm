#include <iostream>
#include <vector>
#include <map>

int main(void)
{
    using std::cin, std::cout;
    int T;
    cin >> T;
    while (T--)
    {
        int n;
        cin >> n;
        std::map<int, int> last;
        std::vector<int> prev(n + 1);
        for (int i = 1; i <= n; ++i)
        {
            int ai;
            cin >> ai;
            


            prev[i] = last[ai];
            last[ai] = i;
        }
    }
}