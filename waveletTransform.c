/**********************************************
*  Filename: waveletTransform.c
*  Description: Performs a 2d wavelet transform on an image
*  Author: Charlie Malohn
*  Date: 12/9/2026
***********************************************/  
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "filter.h"
#include "transform_type.h"

int addHeader(FILE *fp, int sideLength);
int transform(transform_type *type);

int main (int argc, char *argv[])
{ 
    FILE *fp;
    int imagesize = 512*512;
    char c;
	char *filename = "couple.pgm";
    unsigned char *array;

	while((c = getopt(argc,argv,"f:"))!=-1) {
		switch (c)
		{
            case 'f':
                filename = optarg;
                break;
		}
	}


    fp = fopen(filename, "r");

    // check if opened correctly
    if(!fp)
    {
        fputs("Error opening file\n", stderr);
        exit(1);
    }

    
    // Remove the 4 header lines so file can be read properly
    char line[500];
    for (int i=0; i<4; i++)
    {
        fgets(line,500,fp);
        if (i == 2)
        {
            char *w;
            char *h;
            w = strtok(line, " ");
            h = strtok(NULL, "\n");
            imagesize = atoi(w) * atoi(h);
        }
    }
    array = malloc((size_t) imagesize * sizeof(unsigned char));
    fread(array, sizeof(unsigned char), imagesize, fp);

    printf("Processing %s\n", filename);

    //Establish transform types and the filters needed to perform them
    transform_type approx;
    approx.image = array;
    approx.size = imagesize;
    approx.filters = "LL";
    approx.output = "results/approx.pgm";

    transform_type horizontal;
    horizontal.image = array;
    horizontal.size = imagesize;
    horizontal.filters = "LH";
    horizontal.output = "results/lowhigh.pgm";

    transform_type vertical;
    vertical.image = array;
    vertical.size = imagesize;
    vertical.filters = "HL";
    vertical.output = "results/highlow.pgm";

    transform_type diagonal;
    diagonal.image = array;
    diagonal.size = imagesize;
    diagonal.filters = "HH";
    diagonal.output = "results/diagonal.pgm";

    // Transform the image
    transform(&approx);
    transform(&horizontal);
    transform(&vertical);
    transform(&diagonal);

    // Cleanup
    fclose(fp);
    free(array);
    printf("Discrete 2D wavelet transform complete. See results directory for processed images\n");

    return 0;
}

// Adds a header to a .pgm file for this application
int addHeader(FILE *fp, int sideLength)
{
    fputs("P5\n", fp);
    fputs("# Edited by Charlie Malohn\n", fp);
    char dimensionStr[50];
    sprintf(dimensionStr, "%d %d\n", sideLength, sideLength);
    fputs(dimensionStr, fp);
    fputs("255\n", fp);
    return 0;
}

// Transforms an image according to the transform_type struct passed in
int transform(transform_type *type)
{
    int size = type->size;
    unsigned char *mid_array, *fin_array;
    //Image gets smaller after each transformation
    mid_array = malloc((size_t) size * sizeof(unsigned char) / 2);
    fin_array = malloc((size_t) (size * sizeof(unsigned char) / 4));

    printf("%p, %p\n", mid_array, fin_array);
    
    FILE *fp = fopen(type->output, "w");
    if(!fp)
    {
        fputs("Error opening file\n", stderr);
        exit(1);
    }
    int sideLen = sqrt(size);
    addHeader(fp, sideLen/2);

    if (type->filters[0] == 'L')
    {
        horizLowPass(mid_array, type->image, sideLen, sideLen);
    }
    else if (type->filters[0] == 'H')
    {
        horizHighPass(mid_array, type->image, sideLen, sideLen);
    }

    if (type->filters[1] == 'L')
    {
        vertLowPass(fin_array, mid_array, sideLen / 2, sideLen);
    }
    else if (type->filters[1] == 'H')
    {
        vertHighPass(fin_array, mid_array, sideLen / 2, sideLen);
    }

    fwrite(fin_array, sizeof(unsigned char), size/4, fp);

    // Cleanup
    free(mid_array);
    free(fin_array);
    fclose(fp);
    return 0;
}