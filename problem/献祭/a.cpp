    #include <iostream>
    #include <vector>
    using namespace std;

    int main(void)
    {
        ios::sync_with_stdio(0);
        cin.tie(0), cout.tie(0);

        int ans = 0, opt = 0, men = 0, n;
        cin >> n;
        for (int i = 0; i < n; ++i)
        {
            int w;
            cin >> w;
            if (w == 2)
                ++men;
            else if (w == 1)
            {
                if (men > 0)
                    --men, ++ans;
                else if (opt > 0)
                {
                    --opt, ++men;
                }
                else
                {
                    cout << -1;
                    return 0;
                }
            }
            else
            {
                if (men > 0)
                    --men, ++ans, ++opt;
                else
                    ++men;
            }
        }
        cout << ans;
        return 0;
    }