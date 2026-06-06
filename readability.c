#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    string text = get_string("Text: ");
    //letters,words and sentences for the given text
    int letter = 0;
    int word = 0;
    int sentence = 0;
    for (int i = 0; i <= strlen(text); i++)
    {
        if (isalpha(text[i]))
        {
            letter += 1;
        }
        else if (text[i] == ' ')
        {
            word += 1;
        }
        else if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            sentence += 1;
        }
    }
    word++;
    //checking with formula as given in the question
    float L = (float) letter / word * 100;
    float S = (float) sentence / word * 100;
    int index = round(0.0588 * L - 0.296 * S - 15.8);
    //Grade specification for the given text
    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}
