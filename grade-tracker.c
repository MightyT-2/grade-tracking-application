#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gtlib.h"

int main()
{
   char menu_selection; /* The menu option from the user */
   
   printf(  "\nWelcome to the grade tracker program.");
   do
   {
      printf("\n\nPlease make a selection from the menu below:");
      printf("\n\n  A - Create an Assignment");
      printf(  "\n  B - Edit an Assignment");
      printf(  "\n  C - List Assignments");
      printf(  "\n  D - Calculate current grade");
      printf(  "\n  E - Set grade target");
      printf(  "\n  F - Determine points needed for target grade");
      printf(  "\n  G - Quit");
      printf("\n\n >> ");
      get_user_option(&menu_selection);

      switch (menu_selection)
      {
      case 'A':
         create_course();
         break;

      case 'B':

         break;

      case 'C':

         break;

      case 'D':

         break;

      case 'E':

         break;

      case 'F':

         break; 

      case 'G':
         printf("\nThank you for using the program!");
         break;
         
      default:
         printf("\nInvalid input detected.");
      }
   }
   while (menu_selection != 'G');

   return 0;
}
