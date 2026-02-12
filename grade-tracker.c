#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

int main()
{

   /* Initialize NCurses */
   initscr    ();
   cbreak     ();
   noecho     ();
   //curs_set   (0);
   start_color();
   keypad(stdscr, TRUE);
   init_pair(8, COLOR_BLACK, COLOR_WHITE);
   curses_course_menu(stdscr);
   endwin     (); /* End ncurses */

   /* Terminate the program        */
   return 0;
}
