#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

int main()
{
   /* Initialize the curses screen */
   initscr           ();
   
   /* Disable line buffering       */
   cbreak            ();
   
   /* Disable key press echo       */
   noecho            ();
   
   /* Make the cursor invisible    */
   curs_set          (0);
   
   /* Enable terminal colors       */
   start_color       ();
   
   /* Create the course menu       */
   create_course_menu();
   
   /* end the curses screen        */
   endwin            ();

   /* Terminate the program        */
   return 0;
}
