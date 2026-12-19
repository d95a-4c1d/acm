#include <stdio.h>
int add(int a, int b){
    return a+b;
}
main(void){
    printf("This is an addition calculator.\n");
    float x, y, sum = 0;
    printf("input the first number:");
    scanf("%d", &x);
    printf("input the second number:");
    scanf("%d", &y);
    sum = add(x,y);
    printf("sum = %d\n", sum);
}