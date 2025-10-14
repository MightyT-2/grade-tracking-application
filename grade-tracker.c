#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "gtlib.h"

int main()
{
    char menu_selection; /* The menu option from the user */

    printf(    "Welcome to the grade tracker program.");
    printf(  "\nPlease make a selection from the menu below");
    printf("\n\nc - Create an Assignment");
    printf(  "\ne - Edit an Assignment");
    printf(  "\nd - Delete an Assignment");
    scanf ("%c", &menu_selection);

    switch (menu_selection)
    {
        case 'c':
            /* Prompt and receive assignment name and values */
            get_assignment();
            break;

        case 'e':
            /* Edit an existing assignment */
            edit_assignments();
            break;

        case 'd':
            /* Delete an existing assignment */
            delete_assignment(NULL);
            break;

        default:
            printf("\nInvalid input detected, aborting the program.");
            exit(1);
    }

    /* Exit the program */
    return 0;
}
