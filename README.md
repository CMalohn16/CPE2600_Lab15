# CPE2600_Lab15
Final Project for Systems Programming

2D discrete wavelet transform program that processes a .pgm image.

## Running the program

Use make to build the project and run with:

`./wavelet -f <image filename>`

All resulting images are stored in the `/results` directory.

## Outputs

The wavelet transform applies a series of low and high pass filters to a provided image. The first filter removes every other column from the image. The seconds filter removes every other row from the image. This creates a new image that is half the resolution of the original.

`approx.pgm` is an approximation of the provided image at half the resolution. This image is created using two low pass filters.

`lowhigh.pgm` is created using a low pass filter followed by a high pass filter. This isolates and amplifies all horizontal edges in the image.

`highlow.pgm` also uses one low pass and one high pass filter, but the high pass filter comes first. This isolates and amplifies all vertical edges.

`diagonal.pgm` highlights all diagonal edges and is formed using two high pass filters.

## Systems Programming

This program allocates memory in order to store a large array of pixels for each image. It needs one array for the initial image, one between the filters, and one final resulting image. I achieve this using malloc() and free().

The program also uses threads. Adding multithreading was simple, since all resulting images are calculated in parallel.