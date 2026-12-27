#include <stdio.h>

int main() {
    char ch;
    scanf("%c", &ch);

    if (ch >= 'A' && ch <= 'Z') {
        printf("%c\n", ch + 32);
    } else if (ch >= 'a' && ch <= 'z') {
        printf("%c\n", ch - 32);
    } else if (ch >= '0' && ch <= '9') {
        printf("%c 是数字\n", ch);
    } else {
        printf("%c 是其他字符\n", ch);
    }

    return 0;
}