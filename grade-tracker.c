#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gtlib.h"

int main()
{
   char menu_selection[2];   /* The menu option from the user */
   char list_selection[2];   /* The list option from the user */
   char list_selection_2[2]; /* The list option from the user */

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
      scanf ("%1s", menu_selection);

      switch (tolower(menu_selection[0]))
      {
         case 'a':
            /* Prompt and receive assignment name and values */
            save_file_assignment(get_assignment());
            printf("\nYay! It saved!");
            printf("\n\n");
            break;

         case 'b':
            /* Edit an existing assignment */
            edit_assignments();
            break;

         case 'c':
            do 
            {
                /* List the assignments */
               if (count_assignments() < 1)
               {
                  printf("\nYou have no saved assignments.\n");
                  break;
               }
               else
               {
                  printf("\nHow would you like to sort the assignments?\n");
                  printf(  "A - Title\n");
                  printf(  "B - Date\n");
                  printf(  "C - Grade\n");
                  printf(  "D - Point value\n");
                  printf( "\n >> ");
                  scanf ("%1s", list_selection);
                  switch (tolower(list_selection[0]))
                  {

                  case 'a':
                     /* sort_title(); */
                     break;

                  case 'b':
                     /* sort_date(); */
                     break;

                  case 'c':
                     /* sort_grade(); */
                     break;

                  case 'd':
                     /* sort_point(); */
                     break;

                  default:
                     printf("\nInvalid input detected.");
                     printf("\n");
                  }
                  
                  printf("\n\nWould you like to add an additional sorting parameter?");
                  printf(  "\nA - Yes");
                  printf(  "\nB - No");
                  scanf ("%1s", list_selection_2);
               }
            } while (toupper(list_selection_2[0]) == 'A');
            break;

         case 'd':
<<<<<<< HEAD
            calculate_current_grade();
            break;

         case 'e':
            /* Set the target grade for the class                             */
            set_target_grade();
            printf("Target grade is now set to %.2f%%\n", get_target_grade());
            break;

         case 'f':
            /* Determine how many points are necessary to achieve the target  */
            /* grade                                                          */
            calculate_points_needed();
=======
            calculate_current();
            break;

         case 'e':
            set_target();
            break;

         case 'f':
            determine_points();
>>>>>>> 7d60a38 (Update file grade-tracker.c)
            break; 

         case 'g':
            printf("\nThank you for using the program!");
            break;
            
         default:
            printf("\nInvalid input detected.");
            printf("\n");
      }
   } while (toupper(menu_selection[0]) != 'G');

   /*TODO*/
   /* Add Loop */
   /* Add view assignments */
   /* Test each menu option */

   return 0;
}
