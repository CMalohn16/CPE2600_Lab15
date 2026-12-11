/**********************************************
*  Filename: filter.c
*  Description: Filtering methods for wavelet
*  Author: Charlie Malohn
*  Date: 12/9/2026
***********************************************/  

#include "filter.h"

// Low pass filter that removes all odd indexed rows
int horizLowPass(unsigned char *result, unsigned char *input, int width, int height)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x += 2)
        {
            unsigned char first = *(input + x + width * y);
            unsigned char second = *(input + x + width * y + 1);

            unsigned char answer = (first + second) * LOWPASS_SCALE;
            *(result + x / 2 + width * y / 2) = answer;
        }
    }
    return 0;
}

// Low pass filter that removes all odd indexed columns
int vertLowPass(unsigned char *result, unsigned char *input, int width, int height)
{
    for (int y = 0; y < height; y += 2)
    {
        for (int x = 0; x < width; x++)
        {
            unsigned char first = *(input + x + width * y);
            unsigned char second = *(input + x + width * y + width);

            unsigned char answer = (first + second) * LOWPASS_SCALE;
            *(result + x + (width * y / 2)) = answer;
        }
    }
    return 0;
}

// High pass filter that removes all odd indexed rows
int horizHighPass(unsigned char *result, unsigned char *input, int width, int height)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x += 2)
        {
            unsigned char first = *(input + x + width * y);
            unsigned char second = *(input + x + width * y + 1);

            unsigned char answer = abs((first - second) * HIGHPASS_SCALE);
            *(result + x / 2 + width * y / 2) = (unsigned char) answer;
        }
    }
    return 0;
}

// High pass filter that removes all odd indexed columns
int vertHighPass(unsigned char *result, unsigned char *input, int width, int height)
{
    for (int y = 0; y < height; y += 2)
    {
        for (int x = 0; x < width; x++)
        {
            unsigned char first = *(input + x + width * y);
            unsigned char second = *(input + x + width * y + width);

            unsigned char answer = abs((first - second) * HIGHPASS_SCALE);
            *(result + x + (width * y / 2)) = answer;
        }
    }
    return 0;
}