#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gtlib.h"

int main()
{
    char menu_selection[2]; /* The menu option from the user */

    printf(  "\nWelcome to the grade tracker program.");
    do {
      printf(  "\nPlease make a selection from the menu below");
      printf("\n\n  A - Create an Assignment");
      printf(  "\n  B - Edit an Assignment");
      printf(  "\n  C - Quit the program");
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
            break;

         default:
               printf("\nInvalid input detected.");
               printf("\n");
      }
   } while (toupper(menu_selection[0]) != 'C');

    /*TODO*/
    /* Add Loop */
    /* Add view assignments */
    /* Test each menu option */

    /* Exit the program */
    return 0;
}
