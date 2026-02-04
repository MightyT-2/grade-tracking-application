#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

int main()
{
   initscr    ();
   cbreak     ();
   noecho     ();
   curs_set   (0);
   start_color();
   create_course_menu
              ();
   endwin     (); /* End ncurses */

   return 0;
}
