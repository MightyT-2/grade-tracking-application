#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gtlib.h"

int main()
{
   char   menu_selection;   /* The menu option from the user */
   int    course_id,
          course_count,
          input_valid;
   course *course_array,
          *current_course;

   printf(  "\nWelcome to the grade tracker program.");
   do
   {
      printf("\n\nPlease make a selection from the menu below:");
      printf("\n\n  A - View courses and grades");
      printf(  "\n  B - Add course");
      printf(  "\n  C - Edit course");
      printf(  "\n  D - Manage course grades");
      printf(  "\n  E - Quit");
      printf("\n\n >> ");
      get_user_option(&menu_selection);

      switch (menu_selection)
      {
      case 'A':
         display_courses(get_courses(), count_courses(), true);
         break;

      case 'B':
         create_course();
         break;

      case 'C':
         edit_courses();
         break;

      case 'D':
         course_array = get_courses();
         course_count = count_courses();
         display_courses(course_array, course_count, true);

         do
         {
            printf("\nEnter the ID of the course for which you want to manage grades (Enter 0 to cancel): ");
            if ((input_valid = get_int(&course_id)))
            {
               if (!(input_valid = course_id >= 0 && course_id <= course_count))
                  printf("Invalid id");
            }
            else
               printf("Invalid number");
         }
         while (!input_valid);

         if (course_id != 0)
         {
            current_course = course_array;
            while (current_course->id != course_id && course_array - current_course < course_count)
               current_course++;
            
            manage_grades(current_course->file_name);
         }
         free(course_array);
         break;

      case 'E':
         printf("\nThank you for using the program!");
         break;
         
      default:
         printf("\nInvalid input detected.");
         printf("\n");
      }
   }
   while (menu_selection != 'E');

   return 0;
}
