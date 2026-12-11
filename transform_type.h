/**********************************************
*  Filename: transform_type.c
*  Description: Holds information about a certain wavelet transform
*  Author: Charlie Malohn
*  Date: 12/10/2026
***********************************************/  

typedef struct {
    unsigned char *image;
    int size;
    const char *filters;
    const char *output;
} transform_type;