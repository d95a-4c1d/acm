#include <iostream>
#include <map>
#include <string>
using namespace std;

int main(void)
{
    int q;
    cin >> q;

    map<string, int> data;
    while (q--)
    {
        int op, score;
        string name;
        cin >> op;
        if (op == 1)
        {
            cin >> name >> score;
            data[name] = score;
            cout << "OK" << endl;
        }
        else if (op == 2)
        {
            cin >> name;
            auto it = data.find(name);
            if (it != data.end())
                cout << it->second << endl;
            else
                cout << "Not found" << endl;
        }
        else if (op == 3)
        {
            cin >> name;
            auto it = data.find(name);
            if (it != data.end())
            {
                data.erase(it);
                cout << "Deleted successfully" << endl;
            }
            else
                cout << "Not found" << endl;
        }
        else
            cout << data.size() << endl;
    }

    return 0;
}