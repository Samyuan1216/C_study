#include <stdio.h>

void Hanoi(int n);
void f(int i, const char *from, const char *to, const char *other);

int main()
{
    int n = 3;
    Hanoi(n);

    return 0;
}

void Hanoi(int n)
{
    if (n > 0)
    {
        f(n, "左", "右", "中");
    }
}

void f(int i, const char *from, const char *to, const char *other)
{
    if (i == 1)
    {
        printf("移动圆盘1: 从%s边到%s边\n", from, to);
    }
    else
    {
        f(i - 1, from, other, to);
        printf("移动圆盘%d: 从%s边到%s边\n", i, from, to);
        f(i - 1, other, to, from);
    }
}