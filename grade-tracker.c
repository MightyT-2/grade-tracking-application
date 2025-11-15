#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gtlib.h"

int main()
{
   char menu_selection;   /* The menu option from the user */
   int  course_id;
   int  course_count;
   course *course_array;
   course *current_course;


   printf(  "\nWelcome to the grade tracker program.");
   do {
      printf("\n\nPlease make a selection from the menu below:");
      printf("\n\n  A - View classes and grades");
      printf(  "\n  B - Add class");
      printf(  "\n  C - Edit class");
      printf(  "\n  D - Manage class grades");
      printf(  "\n  E - Quit");
      printf("\n\n >> ");
      get_user_option(&menu_selection);

      switch (tolower(menu_selection))
      {
         case 'a':
            display_courses(get_courses(), count_courses());
            break;

         case 'b':
            create_course();
            break;

         case 'c':
            break;

         case 'd':
            course_array = get_courses();
            course_count = count_courses();
            display_courses(course_array, course_count);

            while (1)
            {
               printf("\nPlease enter the ID of the course you want to edit: ");
               if (get_int(&course_id))
               {
                  if (course_id > 0 && course_id <= course_count)
                     break;
                  printf("Invalid id");
                  continue;
               }
               printf("Invalid number");
            }

            current_course = course_array;
            while (current_course->id != course_id && course_array - current_course < course_count)
               current_course++;
            
            manage_grades(current_course->file_name);
            break;

         case 'e':
            printf("\nThank you for using the program!");
            break;
            
         default:
            printf("\nInvalid input detected.");
            printf("\n");
      }
   } while (toupper(menu_selection) != 'F');

   return 0;
}
