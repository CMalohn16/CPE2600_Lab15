/**********************************************
*  Filename: filter.h
*  Description: Filtering method declarations
*  Author: Charlie Malohn
*  Date: 12/9/2026
***********************************************/  

#include <math.h>
#include <stdlib.h>

#define HIGHPASS_SCALE (1 / sqrt(2))
#define LOWPASS_SCALE 0.5

int lowPass(unsigned char *result, unsigned char *input, int width, int height);
int highPass(unsigned char *result, unsigned char *input, int width, int height);

int horizLowPass(unsigned char *result, unsigned char *input, int width, int height);
int vertLowPass(unsigned char *result, unsigned char *input, int width, int height);
int horizHighPass(unsigned char *result, unsigned char *input, int width, int height);
int vertHighPass(unsigned char *result, unsigned char *input, int width, int height);