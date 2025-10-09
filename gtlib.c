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

/* This function is not ready to use. */
assignment *find_assigment(assignment *p_assignment_list, char assignment_name[])
{
   /* The commented sections are waiting for confirmation that we will be */
   assignment *p_current_assignment = p_assignment_list;

   while (strcmp(p_current_assignment->name, assignment_name) != 0 /*&&
          !p_current_assignment->is_last */)
      /*p_current_assignment->p_next_assignment;*/1;

   return p_current_assignment;
}