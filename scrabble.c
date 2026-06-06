#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int player_1(string x, int a[]);

int main(void)
{
    string p1 = get_string("Player 1: ");
    string p2 = get_string("Player 2: ");
    int scores[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};
    int player1 = player_1(p1, scores);
    int player2 = player_1(p2, scores);
    if (player1 > player2)
    {
        printf("Player 1 wins!\n");
    }
    else if (player2 > player1)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

int player_1(string x, int a[])
{
    int count = 0;
    for (int i = 0; i <= strlen(x); i++)
    {
        if (isalpha(x[i]))
        {
            int index = tolower(x[i]) - 'a';
            count += a[index];
        }
    }
    return count;
}
