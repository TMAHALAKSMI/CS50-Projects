#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(int argc, string argv[])
{
    // Check argument count
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    string key = argv[1];

    // Check key length
    if (strlen(key) != 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }

    // Check letters only & no duplicates
    bool digi[26] = {false};

    for (int i = 0; i < 26; i++)
    {
        if (!isalpha(key[i]))
        {
            printf("Key must only contain alphabetic characters.\n");
            return 1;
        }

        int index = tolower(key[i]) - 'a';

        if (digi[index])
        {
            printf("Key must not contain repeated characters.\n");
            return 1;
        }

        digi[index] = true;
    }

    // Get plaintext
    string pt = get_string("plaintext: ");

    printf("ciphertext: ");

    // Encrypt
    for (int i = 0; i < strlen(pt); i++)
    {
        char c = pt[i];

        if (isupper(c))
        {
            printf("%c", toupper(key[c - 'A']));
        }
        else if (islower(c))
        {
            printf("%c", tolower(key[c - 'a']));
        }
        else
        {
            printf("%c", c);
        }
    }

    printf("\n");
    return 0;
}
