/*
  Fractal Wallpaper Generator
  "fracwall.c"
  M. Yamanaka
  email: myamanaka@live.com
  website: csmyamanaka.com
  license: MIT (See included "LICENSE" file for details)
*/

#include "juliamath.h"
#include "bmpfileiopp.h"

int main(){
  
  /*
    create pre-fractal array of iteration values
  */
  int* array = imgIters(1200, 800);

  /*
    create bitmap file
  */
  BMPIS b = {800, 1200, 3, "wallpaper.bmp"};
  char* pv = (char*)malloc(sizeof(char)*1200*800*3);
  
  /*
    simple and tentative colouring scheme: will come up with a better one soon!
  */
  for(int i = 0; i < 1200*800; i++){
    pv[i*3] = (char)(int)(1.0*255*array[i]/iter_max);
    pv[i*3 + 1] = (char)(int)(1.0*255*array[i]/iter_max);
    pv[i*3 + 2] = (char)(int)(1.0*255*array[i]/iter_max);
  }
  writeBMP(b, pv);
  return 0;
}
