#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    int avg = 0;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            avg = (int) round((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) /
                              3.0);
            image[i][j].rgbtRed = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtBlue = avg;
        }
    }

    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    int sepiaRed = 0, sepiaGreen = 0, sepiaBlue = 0;
    // Loop over all pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Compute sepia values
            sepiaRed = (int) round(.393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen +
                                   .189 * image[i][j].rgbtBlue);
            sepiaGreen = (int) round(.349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen +
                                     .168 * image[i][j].rgbtBlue);
            sepiaBlue = (int) round(.272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen +
                                    .131 * image[i][j].rgbtBlue);
            // Update pixel with sepia values
            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }
            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }
            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }
            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp[height][width];
    int wid = 0;
    // Loop over all pixels
    if (wid % 2 == 0)
    {
        wid = width / 2;
    }
    else
    {
        wid = width / 2 + 1;
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < wid; j++)
        {
            // Swap pixels
            temp[i][j] = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = temp[i][j];
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Create a copy of image
    RGBTRIPLE temp[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float tempRed = 0, tempGreen = 0, tempBlue = 0, pxl = 0;
            for (int nest_i = i - 1; nest_i <= i + 1; nest_i++)
            {
                for (int nest_j = j - 1; nest_j <= j + 1; nest_j++)
                {
                    if (nest_i >= 0 && nest_i < height && nest_j >= 0 && nest_j < width)
                    {
                        tempRed += image[nest_i][nest_j].rgbtRed;
                        tempGreen += image[nest_i][nest_j].rgbtGreen;
                        tempBlue += image[nest_i][nest_j].rgbtBlue;

                        pxl++;
                    }
                }
            }
            temp[i][j].rgbtRed = round(tempRed / pxl);
            temp[i][j].rgbtGreen = round(tempGreen / pxl);
            temp[i][j].rgbtBlue = round(tempBlue / pxl);
            RGBTRIPLE copy[height][width];
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = temp[i][j];
        }
    }
    return;
}
