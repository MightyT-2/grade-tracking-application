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
   char       user_choice[2] = "A";
   char       assignment_name[51];
   char       new_name[51];
   float      new_earned_points;
   float      new_total_points;
   date       new_completion_date;        
   assignment editing_assignment;
   
   printf("\nEnter the name of the assignment you want to edit: ");
   scanf ("%50s", editing_assignment);
   /* Jonathan's assignment tester function */
   while (strcmp(toupper(user_choice), "E"))
   {
      printf("\nHow would you like to edit the assignment?");
      printf("\n A) Change the name");
      printf("\n B) Change the completion date");
      printf("\n C) Change the earned points");
      printf("\n D) Change the total points");
      printf("\n E) Stop Editing");
      printf("\n F) Delete assignment")
      printf("\n >> ");
      scanf ("%1s", user_choice);
      if (strcmp(toupper(user_choice), "A"))
      {
         printf("\n\nEnter the new assignment name (Enter \"cancel\" to cancel): ");
         scanf ("%50s", new_name);
         if (strcmp(new_name, "cancel") != 0)
         {
            /* editing_assignment = Jonathan's getter function */
            edit_name(&editing_assignment, new_name);
            /* Jonathan's save function */
            strcpy(assignment_name, new_name);
         }
      }
      else if (strcmp(toupper(user_choice), "B"))
      {
         printf("\n\nEnter the new assignment completion date: ");
         /* New date getter */
         /* editing_assignment = Jonathan's getter function */
         edit_completion_date(&editing_assignment, new_completion_date);
         /* Jonathan's save function */
      }
      else if (strcmp(toupper(user_choice), "C"))
      {
         printf("\n\nEnter the new assignment earned points: ");
         scanf ("%.2f", &new_earned_points);
         /* editing_assignment = Jonathan's getter function */
         edit_earned_points(&editing_assignment, new_earned_points);
         /* Jonathan's save function */
      }
      else if (strcmp(toupper(user_choice), "D"))
      {
         printf("\n\nEnter the new assignment total points: ");
         scanf("%.2f", &new_total_points);
         /* editing_assignment = Jonathan's getter function */
         edit_total_points(&editing_assignment, new_total_points);
         /* Jonathan's save function */
      }
      else if (strcmp(toupper(user_choice), "F"))
      {
         printf("\n\nAre you sure you want to delete the assignment?: (Y/N)");
         char choice;
         scanf("%c", &choice);
          if (toupper(confirm) == 'Y')
            {
                delete_assignments(&editing_assignment); 
                printf("Assignment deleted successfully.\n");
                return; 
            }
            else
            {
                printf("Deletion canceled.\n");
            }
            break;
            /* Jonathan’s remove function placeholder */
      }
      
      
      
      
   }
   /* Ask the user which value he wants to change in the assignment. */
   /* Call the function to change the user's requested value, pass the pointer to the assignment and the new value. */
   return;
}

void edit_name(assignment *p_edit_assignment, char new_name[])
{
   /* Change the assigment's name. */
   strncpy(p_edit_assignment->name, new_name, sizeof(p_edit_assignment->name) - 1);
   p_edit_assignment->name[sizeof(p_edit_assignment->name) - 1] = '\0';
   return;
}

void edit_completion_date(assignment *p_edit_assignment, date new_date)
{
   /* Change the assignment's completion date. */
   p_edit_assignment->completion_date.month = new_date.month;
   p_edit_assignment->completion_date.day   = new_date.day;
   return;
}

void edit_earned_points(assignment *p_edit_assignment, float new_earned_points)
{
   /* Change the assignment's earned points. */
   p_edit_assignment->earned_points = new_earned_points;
   return;
}

void edit_total_points(assignment *p_edit_assignment, float new_total_points)
{
   /* Change the assignment's total points. */
    p_edit_assignment->total_points = new_total_points;
   return;
}

void delete_assignments(assignment *p_edit_assignment)
{
   /* Call Jonathan's remove function without returning the assignment. */
   if (p_edit_assignment == NULL)
        return;
   memset(p_edit_assignment, 0, sizeof(*p_edit_assignment));
}