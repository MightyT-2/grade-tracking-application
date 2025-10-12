#include <stdio.h>
#include "gtlib.h"

int main()
{
    /* Prompt and receive assignment name and values */
    //get_assignment();

    assignment assignments[3];

    *assignments     = create_assignment(9,14,"assignment 1",75.0f,100.0f);
    *(assignments+1) = create_assignment(10,5,"assignment 2",95.0f,100.0f);
    *(assignments+2) = create_assignment(9,14,"assignment 3",69.5f,70.0f);

    display_assignments(assignments, sizeof(assignments) / sizeof(assignment));

    /* Exit the program */
    return 0;
}
