#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Accept a single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open the memory card
    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    uint8_t buffer[512];
    int found = 0;
    int count = 0;
    char filename[8];
    FILE *img = NULL;

    // Read 512-byte blocks
    while (fread(buffer, 1, 512, card) == 512)
    {
        // Check for JPEG header
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            // If already found a JPEG, close it
            if (found)
            {
                fclose(img);
            }

            // Create new JPEG file
            sprintf(filename, "%03i.jpg", count);
            img = fopen(filename, "w");
            count++;
            found = 1;
        }

        // If JPEG has been found, write to it
        if (found)
        {
            fwrite(buffer, 1, 512, img);
        }
    }

    // Close remaining files
    if (img != NULL)
    {
        fclose(img);
    }
    fclose(card);

    return 0;
}
