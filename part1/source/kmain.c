#include "../drivers/fb.h"
 #include "math.h"
 
  /* Function prototypes */ 
  int sum_of_three(int arg1, int arg2, int arg3);
   int square(int x); int max(int a, int b); 
   int kmain(void) { int s = sum_of_three(1, 2, 3); 
    int sq = square(4);  
    int m = max(10, 20); 
    fb_set_color(FB_COLOR_LIGHT_GREEN, FB_COLOR_BLACK);
     fb_clear(); fb_write_at("Aymens Tiny OS - Task 3 framebuffer output", 0, 0);
     fb_set_color(FB_COLOR_LIGHT_CYAN, FB_COLOR_BLACK); 
     fb_write_at("sum_of_three(1,2,3) = ", 0, 2); fb_write_dec(s);
      fb_write_at("square(4) = ", 0, 3); fb_write_dec(sq); 
      fb_write_at("max(10,20) = ", 0, 4); fb_write_dec(m); 
      fb_set_color(FB_COLOR_LIGHT_RED, FB_COLOR_BLACK);
       fb_write_at("Cursor moved to (10,10)", 0, 6); 
       fb_move(10, 10);
        fb_write("X"); /* loop forever */ 
        for (;;)  ; 
        
        return 0; }