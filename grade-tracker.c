#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gtlib.h"

int main()
{
   char menu_selection;   /* The menu option from the user */


   printf(  "\nWelcome to the grade tracker program.");
   do {
      printf("\n\nPlease make a selection from the menu below:");
      printf("\n\n  A - View classes and grades");
      printf(  "\n  B - Add class");
      printf(  "\n  C - Edit class");
      printf(  "\n  D - Delete class");
      printf(  "\n  E - Manage class grades");
      printf(  "\n  F - Quit");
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
            delete_course();
            break;

         case 'e':
            break;

         case 'f':
            printf("\nThank you for using the program!");
            break;
            
         default:
            printf("\nInvalid input detected.");
            printf("\n");
      }
   } while (toupper(menu_selection) != 'E');

   return 0;
}
