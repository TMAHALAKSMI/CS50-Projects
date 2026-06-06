#include <cs50.h>
#include <stdio.h>

void blocks1(int i);
void blocks2(int n);

int main(void)
{
    blocks2(4);
    return 0;
}

void blocks2(int n)
{
    for (int i = 1; i <= n; i++)
    {
        // left spaces
        for (int j = i; j < n; j++)
        {
            printf(" ");
        }

        // left pyramid
        for (int j = 1; j <= i; j++)
        {
            printf("#");
        }

        // gap
        printf("  ");

        // right pyramid
        blocks1(i);

        printf("\n");
    }
}

void blocks1(int m)
{
    for (int j = 1; j <= m; j++)
    {
        printf("#");
    }
}
