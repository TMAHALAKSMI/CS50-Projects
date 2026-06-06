#include <cs50.h>
#include <stdio.h>
int main(void)
{
    // Get input from the user
    string myname = get_string("What's your good name? ");
    printf("Hello, %s\n", myname);
}
