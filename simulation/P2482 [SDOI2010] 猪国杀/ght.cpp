#include <iostream>
#include <string>
#include <stack>
using namespace std;

int main(void)
{
    int T;
    cin >> T;
unsigned long long x;
for (int i = 0; i < T; ++i)
{
        stack<unsigned long long> stk;
        int n;
        cin >> n;

        for (int j = 0; j < n; ++j)
        {
            string op;
            cin >> op;

            if (op == "push")
            {
                cin >> x;
            stk.push(x);
            
            }
            else if (op == "pop")
            {
                if(!stk.empty()){        stk.pop();}else cout<<"Empty"<<endl;
            }
            else if (op == "query")
            {
                             if(!stk.empty()){cout << stk.top() << endl;}
                             else cout << "Anguei!" << endl;

            }
            else if (op == "size")
            {
                cout<<stk.size()<<endl;
                
            }
            else
                cout << "666\n";
        }
    }
}