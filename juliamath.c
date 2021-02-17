/*
  Back-end Math for the Julia/Mandelbrot Set implementation file
  "juliamath.c"
  M. Yamanaka
  email: myamanaka@live.com
  website: csmyamanaka.com
  license: MIT (See included "LICENSE" file for details)
*/

#include "juliamath.h"

int cmplxAdd(float* rz, float* op1, float* op2){
  /*
    op1 ... first operand
    op2 ... second operand
    rz  ... result
  */
  rz[0] = op1[0] + op2[0];
  rz[1] = op1[1] + op2[1];
  return 0;
}

int cmplxMult(float* rz, float* op1, float* op2){
  /*
    op1 ... first operand
    op2 ... second operand
    rz  ... result
  */
  rz[0] = op1[0]*op2[0] - op1[1]*op2[1];
  rz[1] = op1[0]*op2[1] + op1[1]*op2[0];
  return 0;
}

float cmplxLenSq(float* ipt){
  /*
    ipt ... input complex number
  */
  return ipt[0]*ipt[0] + ipt[1]*ipt[1];
}

float convNtoR(int ipt, int sz, float cmin, float cmax){
  /*
    ipt   ... number pending conversion
    sz    ... image length in a given dimension before conversion
    cmin  ... mininum value of a given axis on the complex plane
    cmax  ... maximun " " " etc ...
  */

  /*
    ipt ranges from [0 to sz) and needs to be mapped to [0, 1)
  */

  return ((1.0*ipt)/sz)*(cmax - cmin) + cmin;
}

int fz(float* z, float* C, int* n){
  /*
    z ... z in f(z) = z^2 + C
    C ... C in f(z) = z^2 + C
    n ... current iteration
  */
  if(cmplxLenSq(z) < 4 && *n < iter_max){
    float reg[2]; //temporary register
    cmplxMult(reg, z, z);
    cmplxAdd(z, reg, C);
    (*n)++;
    fz(z, C, n);
  }
  return 0;
}

int* imgIters(int w, int h){
  /*
    w ... width or number of columns
    h ... height or number of rows
  */
  
  //Initialize array that contains the escape for each pixel initialized to 0
  int* data = (int*)malloc(sizeof(int)*w*h);
  for(int i = 0; i < w*h; i++) data[i] = 0;

  //for each pixel, calculate the Re-Im plane conversion then calculate escape count
  for(int i = 0; i < h; i++){
    for(int j = 0; j < w; j++){

      /*
        C + 0 points to 0 + 0i, C + 2 points to the pixel converted to complex coordinates and C + 4 points to the
        pre-selected constant for the Julia set.
      */
      float C[6] = {0, 0, convNtoR(j, w, vx_min, vx_max), convNtoR(i, h, vy_min, vy_max), julia_C[0], julia_C[1]};

      /*
        fractal_flag: 0 creates the mandelbrot set, otherwise julia
        I use a nifty little maneuver with boolean arithmetics to avoid using if-else statements
      */
      fz(C + 2*(fractal_flag != 0), C + 2 + 2*(fractal_flag != 0), data + i*w + j);
    }
  }

  return data;
}
