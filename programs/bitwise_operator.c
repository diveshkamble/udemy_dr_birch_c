#include <stdio.h>

void left_shift()
{
    int x = 3, y = 4;

    printf("This is Bitwise Left Shift example\n");
    puts("The number (x) gets multipled by 2's power of y in x<<y");
    printf("%d << %d = %d\n", x, 1, (x << 1)); // 3 * 2
    printf("%d << %d = %d\n", x, 2, (x << 2)); // 3 * 4
    printf("%d << %d = %d\n", x, y, (x << y)); // 3 * 16
    puts(" ");
    printf("%d << %d = %d\n", 1, x, (1 << x)); // 1 * 8
    printf("%d << %d = %d\n", 2, x, (2 << x)); // 2 * 8
    printf("%d << %d = %d\n", y, x, (y << x)); // 3 * 8
}

void right_shift(){
    int x = 33, y=4;
    printf("This is Bitwise Right Shift example\n");
    puts("The number (x) gets divided by 2's power of y in x>>y");
    printf("%d >> %d = %d\n", x, 1, (x >> 1)); // 3 * 2
    printf("%d >> %d = %d\n", x, 2, (x >> 2)); // 3 * 4
    printf("%d >> %d = %d\n", x, y, (x >> y)); // 3 * 16
    puts(" ");
    printf("%d >> %d = %d\n", 1, x, (1 >> x)); // 1 * 8
    printf("%d >> %d = %d\n", 2, x, (2 >> x)); // 2 * 8
    printf("%d >> %d = %d\n", y, x, (y >> x)); // 3 * 8
}
int main()
{
    left_shift();
    puts("");
    right_shift();
    return 0;
}