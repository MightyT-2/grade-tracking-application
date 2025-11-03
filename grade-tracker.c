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
   char list_selection; /* The list option from the user */
   char selected[] = {'\0', '\0', '\0', '\0'};
   int cmplen = 0;
   compare_function compars[4];
   assignment *p_assignments;
   int num_assignments;
   assignment *p_assignments_completed;
   int num_assignments_completed = 0;
   assignment *p_assignments_not_completed;
   int num_assignments_not_completed = 0;
   int filter_choice = 0;
   
   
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
      menu_selection = tolower(fgets(buffer, sizeof(buffer), stdin)[0]);

      switch (menu_selection)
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
            if (count_assignments() < 1)
            {
               printf("\nYou have no saved assignments.\n");
               break;
            }
            
            memset(compars, 0, sizeof(compars));
            memset(selected, '\0', sizeof(selected));
            cmplen = 0;

            filter_choice = 0;
            num_assignments_completed = 0;
            num_assignments_not_completed = 0;
            p_assignments = get_file_assignments();
            num_assignments = count_assignments();
            p_assignments_completed = assignment_filter(p_assignments, num_assignments, 1, &num_assignments_completed);
            p_assignments_not_completed = assignment_filter(p_assignments, num_assignments, 0, &num_assignments_not_completed);

            do {
               printf("\nHow would you like to sort the assignments?\n");
               printf("A - Title\n");
               printf("B - Date\n");
               printf("C - Grade\n");
               printf("D - Point value\n");
               printf("E - Grade Completed (Filter)\n");
               printf("\n >> ");
               list_selection = tolower(fgets(buffer, sizeof(buffer), stdin)[0]);
               
               if (strchr(selected, list_selection) != NULL)
               {
                  printf("You already selected this parameter.\n");
                  continue;
               }

               switch (list_selection)
               {
               case 'a': compars[cmplen] = namecmp; break;
               case 'b': compars[cmplen] = datecmp; break;
               case 'c': compars[cmplen] = gradepcmp; break;
               case 'd': compars[cmplen] = pointvaluecmp; break;
               case 'e':
                  printf("\nHow would you like to filter the assignments?\n");
                  printf("A - No Filter\n");
                  printf("B - Completed\n");
                  printf("C - Not Completed\n");
                  printf("\n >> ");
                  list_selection = tolower(fgets(buffer, sizeof(buffer), stdin)[0]);
                  switch (list_selection)
                  {
                     case 'a': filter_choice = 0; break;
                     case 'b': filter_choice = 1; break;
                     case 'c': filter_choice = 2; break;
                     default:
                        printf("\nInvalid input detected.\n");
                        continue;
                  }
                  break;
               default:
                  printf("\nInvalid input detected.\n");
                  continue;
               }

               selected[cmplen] = list_selection;
               cmplen++;
               
               if (cmplen >= 2)
                  break;
               
               printf("\nWould you like to add another sorting parameter?");
               printf("\nA - Yes");
               printf("\nB - No\n\n >> ");
               list_selection = tolower(fgets(buffer, sizeof(buffer), stdin)[0]);
               
            } while (list_selection == 'a');
         
            switch(filter_choice)
            {
               case 0:
                  sort(p_assignments, num_assignments, compars, cmplen);
                  display_assignments(p_assignments, num_assignments);
                  break;
               case 1:
                  sort(p_assignments_completed, num_assignments_completed, compars, cmplen);
                  display_assignments(p_assignments_completed, num_assignments_completed);
                  break;
               case 2:
                  sort(p_assignments_not_completed, num_assignments_not_completed, compars, cmplen);
                  display_assignments(p_assignments_not_completed, num_assignments_not_completed);
                  break;
               default:
                  printf("\nInvalid filter detected.\n");
                  continue;
            }
            
            free(p_assignments);
            free(p_assignments_completed);
            free(p_assignments_not_completed);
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
   } while (menu_selection != 'g');

   /*TODO*/
   /* Add Loop */
   /* Add view assignments */
   /* Test each menu option */

   return 0;
}

