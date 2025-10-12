#include <stdio.h>
#include <string.h>
#include "gtlib.h"

assignment create_assignment(int month, int day, char *name, float earned_points, float total_points)
{
    assignment assignment;

    assignment.completion_date.month = month;
    assignment.completion_date.day   = day;
    strcpy(assignment.name, name);
    assignment.earned_points         = earned_points;
    assignment.total_points          = total_points;

    return assignment;
}

assignment get_assignment() /* PROGRAMMERS NOTE: May change all to fgets in the future to match current industry standards */
{
    assignment assignment; /* Local assignment variable */

    /* Prompt the user for the assignment name */
    printf("Please enter the following information:\n");
    printf(     "\tAssignment Name: ");

    /* Flush the input buffer */
    fgets (     assignment.name, sizeof(assignment.name), stdin); 
    assignment.name[strcspn(assignment.name, "\n")] = '\0';

    /* Prompt and receive the completion month number */
    printf(     "\tCompletion Month (number, not name): ");
    scanf (     "%d", &assignment.completion_date.month);

    /* Prompt and receive the completion day number */
    printf(     "\tCompletion Date: ");
    scanf (     "%d", &assignment.completion_date.day);

    /* Prompt and receive the assignment value in points */
    printf(     "\tTotal Points of the Assignment: ");
    scanf (     "%f", &assignment.total_points);

    /* Prompt and receive the points earned on the assignment */
    printf(     "\tPoints Earned on the Assignment: ");
    scanf (     "%f", &assignment.earned_points);

    /* Return the assignment to the calling function */
    return assignment;
}

void display_assignments(assignment *array_start, int number_elements)
{
    for (assignment *p = array_start; p - array_start < number_elements; p++)
    {
        printf("Name:     %s\n", p->name);
        printf("Due Date: %d/%d\n", p->completion_date.month, p->completion_date.day);
        printf("Grade:    %.2f/%.2f\n", p->earned_points, p->total_points);
        printf("\n");
    }
}
