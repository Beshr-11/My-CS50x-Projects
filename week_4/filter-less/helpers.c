#include "helpers.h"
#include "math.h"

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int x = 0; x < width; x++)
        {
            // Calculate the average pixel value.
            float sum = (image[i][x].rgbtBlue + image[i][x].rgbtGreen + image[i][x].rgbtRed) / 3.0;
            int avrg = (int) round(sum);

            // Set each color value to the average value.
            image[i][x].rgbtBlue = avrg;
            image[i][x].rgbtGreen = avrg;
            image[i][x].rgbtRed = avrg;
        }
    }
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int x = 0; x < width; x++)
        {
            float FsepiaRed = (.393 * image[i][x].rgbtRed) + (.769 * image[i][x].rgbtGreen) +
                              (.189 * image[i][x].rgbtBlue);
            float FsepiaGreen = (.349 * image[i][x].rgbtRed) + (.686 * image[i][x].rgbtGreen) +
                                (.168 * image[i][x].rgbtBlue);
            float FsepiaBlue = (.272 * image[i][x].rgbtRed) + (.534 * image[i][x].rgbtGreen) +
                               (.131 * image[i][x].rgbtBlue);

            if (FsepiaRed > 255)
                image[i][x].rgbtRed = 255;
            else
                image[i][x].rgbtRed = round(FsepiaRed);

            if (FsepiaGreen > 255)
                image[i][x].rgbtGreen = 255;
            else
                image[i][x].rgbtGreen = round(FsepiaGreen);

            if (FsepiaBlue > 255)
                image[i][x].rgbtBlue = 255;
            else
                image[i][x].rgbtBlue = round(FsepiaBlue);
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE row[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int x = 0; x < width; x++)
        {
            row[i][x] = image[i][width - 1 - x];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int x = 0; x < width; x++)
        {
            image[i][x] = row[i][x];
        }
    }
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE pry[height][width];
    int up, down, left, right;

    for (int i = 0; i < height; i++)
    {
        if (i != 0)
            up = i - 1;
        else
            up = i;

        if (i != height - 1)
            down = i + 1;
        else
            down = i;

        for (int x = 0; x < width; x++)
        {

            if (x != 0)
                left = x - 1;
            else
                left = x;

            if (x != width - 1)
                right = x + 1;
            else
                right = x;

            // get red and green and blue values in around pixels of the pixel
            int red = 0, green = 0, blue = 0;
            for (int u = up; u <= down; u++)
            {
                for (int f = left; f <= right; f++)
                {
                    red += image[u][f].rgbtRed;
                    green += image[u][f].rgbtGreen;
                    blue += image[u][f].rgbtBlue;
                }
            }

            // get avrg base
            float base = (down - up + 1) * (right - left + 1);

            // get avrg for evrey color
            red = round(red / base);
            green = round(green / base);
            blue = round(blue / base);

            // save avrg value in prymary image
            pry[i][x].rgbtRed = red;
            pry[i][x].rgbtGreen = green;
            pry[i][x].rgbtBlue = blue;
        }
    }

    // get right value of image to image var
    for (int i = 0; i < height; i++)
    {
        for (int x = 0; x < width; x++)
        {
            image[i][x] = pry[i][x];
        }
    }
}
