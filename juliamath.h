/*
  Back-end Math for the Julia/Mandelbrot Set header file
  "juliamath.h"
  M. Yamanaka
  email: myamanaka@live.com
  website: csmyamanaka.com
  license: MIT (See included "LICENSE" file for details)
*/

#pragma once

/*
  I'm using a config file as a part of the source code suckless style
  Please note that the file to edit is "config.c" not "config.h"
*/
#include "config.h"
#include <stdlib.h>

/*
  Complex addition/multiplication
  Both the Mandelbrot and Julia sets are sets of complex numbers thereby necessitating some complex arithmetics.
  The arguments from left to right are:
    float* ... result
    float* ... first operand
    float* ... second operand
  There is a return value of an integer which doesn't do anything for now but
  eventually, I may implement error codes
*/
int cmplxAdd(float*, float*, float*);
int cmplxMult(float*, float*, float*);

/*
  Complex length squared
  The distance from a given complex number to origin of the complex plane (0 + 0i) is the length or the magnitude
  of a complex number. This function calculates this value squared as it is easier to calculate and is equally useful
  in the Julia/Mandelbrot set algorithm.
  The sole argument to this function is:
    float* ... input complex number
  The return value is the result of the calculation
*/
float cmplxLenSq(float*);

/*
  Domain conversion
  Axis-agnostically converts a number in the pixel domain to the complex domain, namely an integer in [0, # of pixels) is
  converted to a float in [min, max).
  The arguments from left to right are:
    int   ... input number in the pixel domain in either axis
    int   ... the length of the axis in the pixel domain
    float ... minimum value of a given axis in the complex plane
    float ... maximum value of a given axis in the complex plane
  The resulting number in the complex plane (irrespective of the axis) is returned.
*/
float convNtoR(int, int, float, float);

/*
  Function of z
  ... or f(z) = z^2 + C as described by the first reference video (labelled [1] in the "README" file under the "Acknowledgment" section).
  Although this isn't a mathematically pure implementation (i.e. doesn't return a complex number), it instead updates the z parameter
  since its address is available to the function. Likewise, variable storing the number of iterations until termination is
  also incremented through reference. In a purely mathematical sense, the termination condition is described in the first reference
  video as the instance where the magnitude of f(z) is greater than 2 but in a practical sense, the video also shows a case where
  it takes many iterations (over 1000 iterations for C = -0.55 + 0.48i in the video) to reach this point in the Mandelbrot set.
  For this reason, the number of iterations is restricted, favouring computational feasibility over accuracy. For my implementation,
  this limit is controlled by the variable "iter_max" in the included configuration file "config.c".
  The second reference video (labelled [2] in the "README" file under "Acknowledgment") shows how this equation can be used to
  generate both the Julia set as well as the Mandelbrot set by adjusting the parameters appropriately (see "imgIters" below for details).
  The arguments from left to right are:
    float*  ... first complex number i.e. z
    float*  ... second complex number i.e. C
    int*    ... address keeping track of current iteration count
  The return value is unused but may be used in the future to indicate errors.
*/
int fz(float*, float*, int*);

/*
  Iteration values over the image
  For every pixel in the resulting image, this function uses the above function "fz" or f(z) = z^2 + C to calculate the number of iterations
  to reach the aforementioned termination conditions. According to the second reference video (See [2] in README), the Mandelbrot and Julia
  sets begin their respective iteration processes by determining which of the variables in the equation f(z) = z^2 + C corresponds to the pixel
  values and which is constant. The reference video provides a helpful chart showing that for the Mandelbrot set, C corresponds to the pixel
  values and the initial z value is 0 whereas, for the Julia set, the z corresponds to the pixel values and C is a pre-selected constant which
  determines the appearance of the resulting fractal. In my implementation, the user can choose this value in the configuration file "config.c"
  by modifying the value of the variable "julia_C". Based on this reference video, my understanding is that any value reasonably close to and within
  the borders of the mandelbrot set should produce reasonably nice looking Julia fractals. I have done some experimenting with different C values
  and found that C = -0.1 - i (i.e. julia_C[2] = {-0.1, -1}) looks ok at 30 iterations (i.e. iter_max = 30 in "config.c").
  The variable "fractal_flag" in "config.c" determines which type of fractal is generated (0 ... mandelbrot, else julia). 
  The arguments from left to right are:
    int ... width
    int ... height
  The resulting array is returned.
*/
int* imgIters(int, int);
