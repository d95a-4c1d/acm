#include <iostream>
#include <string>
using namespace std;

int main(void)
{
    int T;
    cin >> T;

    for (int _ = 0; _ < T; ++_)
    {
        int n;
        cin >> n;

        for (int _ = 0; _ < n; ++_)
        {
            string op;
            cin >> op;

            if (op == "push")
            {
                // do something
            }
            else if (op == "pop")
            {
                // do something
            }
            else if (op == "query")
            {
                // do something
            }
            else if (op == "size")
            {
                // do something
            }
            else
                cout << "666数据都错了\n";
        }
    }
}