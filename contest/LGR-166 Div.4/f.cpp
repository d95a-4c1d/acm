#include <cstdio>
#include <vector>
using namespace std;

int main(void)
{
    int n, m;
    scanf("%d%d", &n, &m);
    vector<vector<int>> A(2 * n, vector<int>(2 * m));
    for(int i = 0; i < 2 * n; ++i)
        for(int j = 0; j < 2 * m; ++j)
            scanf("%d", &A[i][j]);
    vector<vector<int>> B(2 * n, vector<int>(m));
    for(int i = 0; i < 2 * n; ++i)
        for(int j = 0; j < m; ++j)
            B[i][j] = A[i][j * 2] + A[i][j * 2 + 1];
    vector<vector<int>> C(n, vector<int>(m));
    for(int i = 0; i < n; ++i)
        for(int j = 0; j < m; ++j)
            C[i][j] = B[i * 2][j] + B[i * 2 + 1][j];
    vector<vector<int>> D(m, vector<int>(n));
    for(int i = 0; i < m; ++i)
        for(int j = 0; j < n; ++j)
            D[i][j] = C[j][i];
    for(int i = 0; i < m; ++i)
    {
        for(int j = 0; j < n; ++j)
            printf("%d ", D[i][j]);
        putchar('\n');
    }
    return 0;
}