#include <cstdio>
#include <algorithm>

int vis[11454];
// 排序
void sort(int in[], int out[], int size)
{
    for(int i = 0; i < size; i++) vis[i] = 0;
    for(int i = 0; i < size; i++)
    {
        int min = 10000, p = -1;
        for(int j = 0; j < size; j++)
            if(in[j] < min && vis[j] != 1) min = in[j], p = j;
        out[i] = min;
        vis[p] = 1;
    }
}

void swp(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

void sort2(int in[], int out[], int size)
{
    for(int i = 0; i < size; i++) out[i] = in[i];
    while(1)
    {
        int finish = 1;
        for(int j = 0; j < size - 1; j++)
            if(out[j] > out[j+1]) swp(&out[j], &out[j+1]), finish = 0;
        if(finish == 1) break;
    }
}

int main(void)
{
    int a = 9, b = 10;
    int input[6] = {1, 1, 4, 5, 1, 4};
    int output[6];
    std::sort(input, input + 6);
    for(int i = 0; i < 6; i++)
        printf("%d ", input[i]);
    return 0;
}

/*
n^2
n*log2n;
*/