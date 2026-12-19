
#include <iostream>

using namespace std;

int main(void)
{
    
    

    // if 和 else 后面都接单条语句

    int score;
    cin >> score;
    if (score >= 130) // 如果
    { // 那么执行下面两句
        cout << "Wow!" << endl;
        cout << "Teach me!" << endl;
    }
    
    
    
    
        else
        cout << "Hey!" << endl;
    

    // if 和 else 后面都接多条语句
    if (score >= 130)
    {
        cout << "Wow!" << endl;
        cout << "Teach me!" << endl;
    }
    else
    {
        cout << "Hey!" << endl;
        cout << "Too bad!" << endl;
    }


}