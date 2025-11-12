#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gtlib.h"

int main()
{
   char menu_selection[2];   /* The menu option from the user */


   printf(  "\nWelcome to the grade tracker program.");
   do {
      printf("\n\nPlease make a selection from the menu below:");
      printf("\n\n  A - View classes and grades");
      printf(  "\n  B - Add class");
      printf(  "\n  C - Edit class");
      printf(  "\n  D - Manage class grades");
      printf(  "\n  E - Quit");
      printf("\n\n >> ");
      scanf ("%1s", menu_selection);

      switch (tolower(menu_selection[0]))
      {
         case 'a':
            /* Prompt and receive assignment name and values */
            break;

         case 'b':
            /* Edit an existing assignment */
            break;

         case 'c':
            break;

         case 'd':
            break;

         case 'e':
            printf("\nThank you for using the program!");
            break;
            
         default:
            printf("\nInvalid input detected.");
            printf("\n");
      }
   } while (toupper(menu_selection[0]) != 'E');

   /*TODO*/
   /* Add Loop */
   /* Add view assignments */
   /* Test each menu option */

   return 0;
}
