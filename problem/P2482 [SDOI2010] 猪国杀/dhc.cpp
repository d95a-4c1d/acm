#include <bits/stdc++.h>
using namespace std;
int  main(void)
{
    int T;
    cin >> T;
    unsigned long long x;
    for (int i= 0; i < T; ++i)
    {
        stack<unsigned long long> stk;
        int op_cnt;
        cin >> op_cnt;

        for (int _ = 0; _ < op_cnt; ++_)
        {
            string op;
            cin >> op;

            if (op == "push")
            {
                cin>>x;
                stk.push(x);
            }
            else if (op == "pop")
            {
                  if(!stk.empty()){        stk.pop();}
                  
            }
            else if (op == "query")
            {
                if(!stk.empty()){cout << stk.top() << " ";}
            }
            else if (op == "size")
            {
                int s=stk.size();
            }
            else
                cout << "666\n";
        }
    }
    return 0;
}