/*
  Configuration File Header
  "config.h"
  M. Yamanaka
  email: myamanaka@live.com
  website: csmyamanaka.com
  license: MIT (See included "LICENSE" file for details)
*/

#pragma once

/*
  I have borrowed a design concept from Suckless Software and made the
  configuration file a component of the source code to be compiled with
  the rest of the software.
  
  NOTE!!
  Please do not edit the values here. This is a header file and should
  not have any assignments. PLEASE!!!! edit the source file "config.c".
  I know you normally edit the header files for Suckless programs
  but in this case, please edit the source file.
*/

/*
  Your output image details.
  It might be nice to have an image that is exactly your screen size.
  By default, this set to my screen size.
*/


const char* img_name;
int img_width;
int img_height;

/*
  The fractal window on the complex plane. The image details above are converted in the program to match
  these values. By default, I adjusted the vertical max and min values to that the image doesn't get
  stretched horizontally but this can be changed to whatever the user wants.
*/
float vx_min;
float vx_max;
float vy_min;
float vy_max;

/*
  maximum number of iterations f(z) or "fz" in "juliamath.h" before the recursion terminates.
*/
int iter_max;

/*
  Fractal flag
  If this value is 0, the program generates the Mandelbrot set. Otherwise, it produces a Julia set.
*/
int fractal_flag;

/*
  Pre-selected constant value for the Julia set {re, im}.
  By default, I have C = -0.1 - i. I tried several values experimentally and found I like this one.
*/
float julia_C[2];

