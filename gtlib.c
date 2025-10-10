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

void edit_assignments()
{
   /* Ask the user which assignment he wants to change. */
   /* Ask the user which value he wants to change in the assignment. */
   /* Call the function to change the user's requested value, pass the pointer to the assignment and the new value. */
   return;
}

void edit_name(assignment *p_edit_assignment, char new_name[])
{
   /* Change the assignment's name. */
   return;
}

void edit_completion_date(assignment *p_edit_assignment, date new_date)
{
   /* Change the assignment's completion date. */
   return;
}

void edit_earned_points(assignment *p_edit_assignment, float new_earned_points)
{
   /* Change the assignment's earned points. */
   return;
}

void edit_total_points(assignment *p_edit_assignment, float new_total_points)
{
   /* Change the assignment's total points. */
   return;
}

void delete_assignments()
{
   /* Call Jonathan's remove function without returning the assignment. */
   return;
}