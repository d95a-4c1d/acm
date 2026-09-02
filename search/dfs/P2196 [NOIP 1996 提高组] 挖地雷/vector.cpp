#include <vector> // 头文件 (万能头已经包含)
using namespace std;
int main(void)
{
    int n, m;
    int b[n]; // 不要这样写
    vector<int> a(n); // 预先定义大小为 n
    vector<int> v; // 不写就默认大小是 0
    v.push_back(6); // 在数组最后放一个数
    v.pop_back(); // 把最后一个拿出来
    v.size(); // 查询数组当前大小
    v.resize(m); // 更改数组当前大小为m，多出部分补0，不够的扣掉
    // v[0] ~ v[v.size() - 1] 可以用
    for (int i = 0; i < v.size(); ++i) // 遍历数组
        v[i]; // 和以前的数组一样用下标访问
}