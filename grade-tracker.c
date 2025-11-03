#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gtlib.h"

int main()
{
   char buffer[10];     /* Input buffer */
   char menu_selection; /* The menu option from the user */
   
   printf(  "\nWelcome to the grade tracker program.");
   do {
      printf("\n\nPlease make a selection from the menu below:");
      printf("\n\n  A - Create an Assignment");
      printf(  "\n  B - Edit an Assignment");
      printf(  "\n  C - List Assignments");
      printf(  "\n  D - Calculate current grade");
      printf(  "\n  E - Set grade target");
      printf(  "\n  F - Determine points needed for target grade");
      printf(  "\n  G - Quit");
      printf("\n\n >> ");

      sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &menu_selection);
      menu_selection = toupper(menu_selection);

      switch (menu_selection)
      {
      case 'B':
         /* Prompt and receive assignment name and values */
         save_file_assignment(get_assignment());
         printf("\nYay! It saved!");
         printf("\n\n");
         break;

      case 'A':
         /* Edit an existing assignment */
         edit_assignments();
         break;

      case 'C':
         list_assignments();
         break;

      case 'D':
         calculate_current_grade();
         break;

      case 'E':
         /* Set the target grade for the class                             */
         set_target_grade();
         printf("Target grade is now set to %.2f%%\n", get_target_grade());
         break;

      case 'F':
         /* Determine how many points are necessary to achieve the target  */
         /* grade                                                          */
         calculate_points_needed();
         break; 

      case 'G':
         printf("\nThank you for using the program!");
         break;
         
      default:
         printf("\nInvalid input detected.");
         printf("\n");
      }
   } while (menu_selection != 'G');

   return 0;
}
