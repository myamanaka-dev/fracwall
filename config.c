/*
  Configuration File Source
  "config.c"
  M. Yamanaka
  email: myamanaka@live.com
  website: csmyamanaka.com
  license: MIT (See included "LICENSE" file for details)
*/

#include "config.h"

/*
  This is the config file to edit.

  While I am definitely borrowing from Suckless's design principles,
  I am still dividing the source from the header.
  
  If I may say so myself, I believe that the variable names are sufficiently
  descriptive but if not, the description of the variables are available in
  the header file, "config.h"
*/

const char* img_name = "wallpaper.bmp";
int img_width = 1366;
int img_height = 768;

/*
  min/max on X and Y axes
*/
float vx_min = -1.5;//-2;
float vx_max = 1.5;//2;
float vy_min = -1.5;//-2;
float vy_max = 1.5;//2;

int iter_max = 30;

/*
  0 for mandelbrot, else julia
*/
int fractal_flag = 0;

float julia_C[2] = {-0.5, -1};

