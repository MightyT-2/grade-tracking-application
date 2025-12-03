#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
//#include <menu.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

int main()
{
   char   menu_selection;   /* The menu option from the user */
   int    course_id,
          course_count,
          input_valid;
   course *course_array,
          *current_course;
   //create_course();

   initscr();
   cbreak();  
   noecho();
   curs_set(0);
   start_color();

   assignment new_assignment = {
      .id = 42,
      // Initialize the nested 'date' struct (removed .year)
      .completion_date = {
         .day = 15,
         .month = 12
      },
      // Initialize the name field
      .name = "Final Project Report 1", // The array is automatically copied from the string literal
      .earned_points = 0.0f,
      .total_points = 100.0f,
      .completed = 0 // 0 for incomplete, 1 for complete
   };

   save_file_assignment("save-files/Math-assignments.bin", new_assignment);

//    char *menu_options[] = {
//         "View Current Courses", // String 1
//         "Add New Course",       // String 2
//         "Edit Existing Course", // String 3
//         "Exit Program"          // String 4

//     };

   char *menu_options[] = {
      "1---------",
      "2---------",
      "3---------",
      "4---------",
      "5---------",
      "6---------",
      "7---------",
      "8---------",
      "9---------",
      "10--------",
      "11--------",
      "12--------",
      "13--------",
      "14--------",
      "15--------",
      "16--------",
      "17--------",
      "18--------",
      "19--------",
      "20--------",
      "21--------",
      "22--------",
      "23--------",
      "24--------",
      "25--------",
      "26--------",
      "27--------",
      "28--------",
      "29--------",
      "30--------"
   };
   create_course_menu();

   endwin(); /* End ncurses */

   // printf(  "\nWelcome to the grade tracker program.");
   // do
   // {
   //    printf("\n\nPlease make a selection from the menu below:");
   //    printf("\n\n  A - View courses and grades");
   //    printf(  "\n  B - Add course");
   //    printf(  "\n  C - Edit course");
   //    printf(  "\n  D - Manage course grades");
   //    printf(  "\n  E - Quit");
   //    printf("\n\n >> ");
   //    get_user_option(&menu_selection);

   //    switch (menu_selection)
   //    {
   //    case 'A':
   //       display_courses(get_courses(), count_courses(), true);
   //       break;

   //    case 'B':
   //       create_course();
   //       break;

   //    case 'C':
   //       edit_courses();
   //       break;

   //    case 'D':
   //       course_array = get_courses();
   //       course_count = count_courses();
   //       display_courses(course_array, course_count, true);

   //       do
   //       {
   //          printf("\nEnter the ID of the course for which you want to manage grades (Enter 0 to cancel): ");
   //          if ((input_valid = get_int(&course_id)))
   //          {
   //             if (!(input_valid = course_id >= 0 && course_id <= course_count))
   //                printf("Invalid id");
   //          }
   //          else
   //             printf("Invalid number");
   //       }
   //       while (!input_valid);

   //       if (course_id != 0)
   //       {
   //          current_course = course_array;
   //          while (current_course->id != course_id && course_array - current_course < course_count)
   //             current_course++;
            
   //          manage_grades(current_course->file_name);
   //       }
   //       free(course_array);
   //       break;

   //    case 'E':
   //       printf("\nThank you for using the program!");
   //       break;
         
   //    default:
   //       printf("\nInvalid input detected.");
   //       printf("\n");
   //    }
   // }
   // while (menu_selection != 'E');

   return 0;
}
