#include<bits/stdc++.h>
using namespace std;

int h, l, Map[1000+5][1000+5],  sum=0, ans_h[1000000+5], ans_l[1000000+5], s=0;
int t, x_1, x_2, y_1, y_2, gd1, gd2;

int main()
{
    cin>>h>>l;
    
    for(int I=1;I<=h;)//从1开始，h行     /* 根据输入的行列数，生成 char 2维数组，并对其输入 */ 
    {
                
        for(int i=1;i<=l;i++)//从1开始，l行     /* 根据输入的行列数，生成 char 2维数组，并对其输入 */
        {
            cin>>Map[I][i];
        }
        I++;
    }
    
    cin>>t;
    
    for(int i=0;i<t;i++)//从0开始，t次        /* 进行地理变迁 */
    {
        cin>>x_1>>y_1>>x_2>>y_2;
        
        swap(Map[x_1][y_1],Map[x_2][y_2]);//swap  也许是用来交换前后两个的值的 
    }
    
    for(int I=1;I<=h;)//从1开始，h行     /* 不停更新坐标找山峰，并记录山峰总数和坐标 */
    {
                
        for(int i=1;i<=l;i++)//从1开始，l行
        {
            if( Map[I][i]>Map[I][i-1] && Map[I][i]>Map[I][i+1] && Map[I][i]>Map[I-1][i] && Map[I][i]>Map[I+1][i] )//判断当前坐标是否满足山峰条件 
            {
                sum++;//增加山峰总数
                
                s++;
                ans_h[s]=I;//记录山峰 行 坐标 
                ans_l[s]=i;//记录山峰 列 坐标
            }
        }
        I++;
    }
    
    cout<<sum<<'\n'; //输出山峰总数 
    
    if(s!=0)//输出每个山峰的坐标 
    {
        for(int i=1;i<=s;i++)
        {
            cout<<ans_h[i]<<" "<<ans_l[i]<<"\n";
        }
        s=0;
    }
    
    
    return 0;
}