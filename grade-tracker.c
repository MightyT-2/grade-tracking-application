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
   int cmplen = 0;
   compare_function compars[2];
   assignment *p_assignments;
   int num_assignments;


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
               memset(compars, 0, sizeof(compars));
               if (count_assignments() < 1)
               {
                  printf("\nYou have no saved assignments.\n");
                  break;
               }
               else
               {
                  printf("\nHow would you like to sort the assignments?\n");
                  printf("A - Title\n");
                  printf("B - Date\n");
                  printf("C - Grade\n");
                  printf("D - Point value\n");
                  printf("\n >> ");
                  scanf("%1s", list_selection);
                  switch (tolower(list_selection[0]))
                  {

                  case 'a':

                     compars[0] = namecmp;
                     break;

                  case 'b':
                     compars[0] = datecmp;
                     break;

                  case 'c':
                     compars[0] = gradepcmp;
                     break;

                  case 'd':
                     compars[0] = pointvaluecmp;
                     break;

                  default:
                     printf("\nInvalid input detected.");
                     printf("\n");
                  }
                  
                  p_assignments = get_file_assignments();
                  num_assignments = count_assignments();
                  sort(p_assignments, num_assignments, compars, 2);
                  display_assignments(p_assignments, num_assignments);

                  printf("\n\nWould you like to add an additional sorting parameter?");
                  printf("\nA - Yes");
                  printf("\nB - No\n\n >>");
                  scanf("%1s", list_selection);
               }
            } while (toupper(list_selection[0]) == 'A');
            free(p_assignments);
            break;

         case 'd':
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
