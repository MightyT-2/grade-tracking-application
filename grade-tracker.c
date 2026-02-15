#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <ncursesw/curses.h>
#include <signal.h>
#include "gtlib.h"

/******************************************************************************/
/*                             Function Prototypes                            */
/******************************************************************************/
void        set_up_signal_handlers();
   /* Sets up signal-handling                                                 */
static void finish                (int signal);
   /* Signal handler to clean up and exit                                     */

/******************************************************************************/
/*                               Main Function                                */
/******************************************************************************/
int main()
{
   /* Initialize NCurses                                                      */
   initscr    ();
   cbreak     ();
   noecho     ();
   // curs_set   (0);
   start_color();
   keypad     (stdscr, TRUE);
   init_pair  (8, COLOR_BLACK, COLOR_WHITE);
   curses_course_menu
              (stdscr);
   /*{ /* TODO: for debugging (and uncomment the above) *//*
      course *p_course_list   = get_courses();
      int    course_count = count_courses();
      
      //assignment *p_assignment_list = 
      
      curses_filter_assignments(stdscr, p_course_list, &assignment_count);
   }*/

   /* Terminate the program                                                   */
   finish(0);
}

/******************************************************************************/
/*                          Sets up signal-handling                           */
/******************************************************************************/
void set_up_signal_handlers()
{
   struct sigaction exit_signal_handler; /* Signal handler for quitting       */
   const int        finish_signals[] = {SIGINT, SIGTERM, SIGSEGV};
                                         /* The signals which should cause    */
                                         /* the program to clean up and exit  */
         int        current_signal;      /* The index of the current signal   */
   
   /* Set up signal-handling                                                  */
   sigemptyset(&exit_signal_handler.sa_mask);
   exit_signal_handler.sa_flags   = 0;
   exit_signal_handler.sa_handler = finish;
   for (current_signal = 1;
        current_signal <= sizeof(finish_signals) / sizeof(*finish_signals);
        current_signal++)
      if (sigaction(finish_signals[current_signal - 1], &exit_signal_handler, NULL)
                                                                          == -1)
      {
         printf("\n\nERROR: An error occurred in main().");
         printf(  "\n       Unable to assign a signal handler.");
         printf(    "       Program is aborting.");
         exit  (EXIT_FAILURE);
      }
}

/******************************************************************************/
/*                    Signal handler to clean up and exit                     */
/******************************************************************************/
static void finish(int signal)
{
   endwin();
   exit(0);
}
