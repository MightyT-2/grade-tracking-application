#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "gtlib.h"

#define ASGMT_FILE_NAME "save-files/assignments.bin"

assignment create_assignment(int id, int month, int day, char *name, float earned_points, float total_points)
{
   assignment assignment;

   assignment.id                    = id;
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
   scanf(" ");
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
   assignment *p;

   for (p = array_start; p - array_start < number_elements; p++)
   {
      printf("\nName:     %s\n", p->name);
      printf("Due Date: %d/%d\n", p->completion_date.month, p->completion_date.day);
      printf("Grade:    %.2f/%.2f\n", p->earned_points, p->total_points);
      printf("\n");
   }
}

/******************************************************************************/
/* File management functions                                                  */
/******************************************************************************/
/* Save a new assignment to the file. Returns whether the save was successful. */
int save_file_assignment(assignment new_assignment)
{
   FILE *asgmt_file;  /* Points to assignments save file                      */
   int  save_success; /* Tells if the data was successfully added to the file */
   
   /* Open the assignments save file in append mode */
   asgmt_file = fopen(ASGMT_FILE_NAME, "ab");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: Error writing to %s. Program aborting.", ASGMT_FILE_NAME);
      exit  (1);
   }

   /* Add the new assignment */
   save_success = fwrite(&new_assignment, sizeof(assignment), 1, asgmt_file);

   /* Close the file and return the success flag */
   fclose(asgmt_file);
   return save_success == 1;
}

/* Get the number of assignments being stored in the file */
int count_assignments()
{
   FILE *asgmt_file;        /* Points to assignments save file   */
   long file_size;          /* Length of the save file           */
   int  number_assignments; /* Number of assignments in the file */

   /* Open the assignments save file in read mode */
   asgmt_file = fopen(ASGMT_FILE_NAME, "rb");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", ASGMT_FILE_NAME);
      exit  (1);
   }

   /* Count the number of assignments */
   fseek(asgmt_file, 0, SEEK_END);
   file_size = ftell(asgmt_file);
   fclose(asgmt_file);
   if (sizeof(assignment) == 0)
   {
      number_assignments = 0;
   }
   else
   {
      number_assignments = (int)file_size / sizeof(assignment);
   }

   return number_assignments;
}

/* Returns a pointer to a new array containing all assignments from the file */
assignment *get_file_assignments()
{
   FILE       *asgmt_file;        /* Points to assignments save file        */
   int        number_assignments; /* Number of assignments in the file      */
   assignment *p_assignments;     /* Points to the list of assignments      */

   number_assignments = count_assignments();

   if (number_assignments == 0)
   {
      return NULL;
   }

   /* Allocate memory for the list of assignments */
   if ((p_assignments = (assignment*)malloc((number_assignments * sizeof(assignment)))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the assignment list.");
      printf(  "         Program is aborting.");
      exit  (1);
   }

   /* Load the data from the file into the assignments list */
   asgmt_file = fopen(ASGMT_FILE_NAME, "rb");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", ASGMT_FILE_NAME);
      exit  (1);
   }
   fread(p_assignments, sizeof(assignment), number_assignments, asgmt_file);
   fclose(asgmt_file);
   return p_assignments;
}

/* Delete an assignment of a given name from the file. Returns whether the */
/* deletion was successful.                                                */
int delete_assignment(char *p_assignment_name)
{
   FILE       *asgmt_file;        /* Points to assignments save file      */
   FILE       *temp_asgmt_file;   /* Temporary assignment file            */
   int        delete_success = 1; /* Tells if the deletion was successful */
   int        number_deleted = 0; /* Number of assignments deleted        */
   assignment asgmt;              /* Each assignment in the file          */
   char       temp_file_name[] = "temp-assignments.bin";
                                  /* Name of the temporary file           */

   /* Open the assignment save file in read mode and the temporary file in */
   /* write mode                                                           */
   asgmt_file      = fopen(ASGMT_FILE_NAME, "rb");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", ASGMT_FILE_NAME);
      exit  (1);
   }
   temp_asgmt_file = fopen(temp_file_name, "wb");
   if (temp_asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", temp_file_name);
      exit  (1);
   }

   /* Loop through the assignments file until the end is reached, copying all */
   /* assignments except the deleted one into the temporary file              */
   while (fread(&asgmt, sizeof(assignment), 1, asgmt_file))
   {
      if (strcmp(asgmt.name, p_assignment_name) != 0)
      {
         delete_success *= fwrite(&asgmt, sizeof(assignment), 1, temp_asgmt_file);
      }
      else
      {
         number_deleted += 1;
      }
   }
   if (number_deleted == 0)
   {
      printf("\n\nWARNING: No assignment named %s found.", p_assignment_name);
   }
   if (number_deleted > 1)
   {
      printf("\n\nWARNING: Multiple assignments named %s deleted.", p_assignment_name);
   }
   fclose(asgmt_file);
   fclose(temp_asgmt_file);

   /* Delete the temporary file */
   if (remove(ASGMT_FILE_NAME) != 0)
   {
      printf("\n\nERROR: Unable to delete %s file", ASGMT_FILE_NAME);
   }

   /* Rename the temporary file */
   if (rename(temp_file_name, ASGMT_FILE_NAME))
   {
      printf("\n\nERROR: Unable to rename file %s.", temp_file_name);
      printf(  "\n       Program aborting.");
   }

   return delete_success;
   
}

void edit_assignments()
{
   char       user_choice[2] = "A";
   char       continue_str[2] = "B";
   char       assignment_name[31];
   char       new_name[31];
   float      new_earned_points;
   float      new_total_points;
   date       new_completion_date;        
   assignment *editing_assignment;
   assignment *assignment_array;
   int        array_length;
   int        assignment_found = 0;
   int        prompt_to_continue = 1;
   
   assignment_array   = get_file_assignments();
   array_length       = count_assignments();
   editing_assignment = assignment_array;
   
   do
   {
      if (editing_assignment == assignment_array)
      {
         printf("\nEnter the name of the assignment you want to edit (Enter \"cancel\" to cancel): ");
      }
      else
      {
         printf("\nThat assignment doesn't exist, try again: ");
      }
      scanf ("%30s", assignment_name);
      editing_assignment = assignment_array;
      while ((editing_assignment - assignment_array) < array_length &&
            strcmp(editing_assignment->name, assignment_name) != 0)
      {
         editing_assignment++;
      }

      if ((editing_assignment - assignment_array) < array_length)
      {
         assignment_found = 1;
      }
      else
      {
         assignment_found = 0;
      }

   } while (assignment_found == 0);

   /* Jonathan's assignment tester function */
   while (toupper(user_choice[0]) != 'E')
   {
      printf(  "\nHow would you like to edit the assignment?");
      printf("\n\n  A - Change the name");
      printf(  "\n  B - Change the completion date");
      printf(  "\n  C - Change the earned points");
      printf(  "\n  D - Change the total points");
      printf(  "\n  E - Display assignment");
      printf(  "\n  F - Delete assignment");
      printf(  "\n  G - Stop Editing");
      printf("\n\n >> ");
      scanf ("%1s", user_choice);
      if (toupper(user_choice[0]) == 'A')
      {
         printf("\nEnter the new assignment name (Enter \"cancel\" to cancel): ");
         scanf ("%30s", new_name);
         if (strcmp(new_name, "cancel") != 0)
         {
            edit_name(editing_assignment, new_name);
            save_file_assignment(*editing_assignment);
            strcpy(assignment_name, new_name);
            printf("\nSuccess! The name was changed.");
         }
      }
      else if (toupper(user_choice[0]) == 'B')
      {
         printf(  "\nEnter the new assignment completion date: ");
         printf("\n\n - Enter the new month: ");
         scanf ("%d", &new_completion_date.month);
         printf(    " - Enter the new day: ");
         scanf ("%d", &new_completion_date.day);
         edit_completion_date(editing_assignment, new_completion_date);
      }
      else if (toupper(user_choice[0]) == 'C')
      {
         printf("\nEnter the new assignment earned points: ");
         scanf ("%f", &new_earned_points);
         /* editing_assignment = Jonathan's getter function */
         edit_earned_points(editing_assignment, new_earned_points);
      }
      else if (toupper(user_choice[0]) == 'D')
      {
         printf("\nEnter the new assignment total points: ");
         scanf("%f", &new_total_points);
         /* editing_assignment = Jonathan's getter function */
         edit_total_points(editing_assignment, new_total_points);
      }
      else if (toupper(user_choice[0]) == 'E')
      {
         display_assignments(editing_assignment, 1);
      }
      else if (toupper(user_choice[0]) == 'F')
      {
         printf("\nAre you sure you want to delete the assignment? (Y/N): ");
         char choice;
         scanf(" %c", &choice);
         if (toupper(choice) == 'Y')
         {
            delete_assignments(editing_assignment); 
            printf("\nAssignment deleted successfully.\n");
         }
         else
         {
            printf("\nDeletion canceled\n");
         }
      }
      else if (toupper(user_choice[0]) == 'G')
      {
         prompt_to_continue = 0;
      }

      if(prompt_to_continue == 1)
      {
         if(toupper(user_choice[0]) != 'F')
         {
            /* Display the edited assignment for the user to see changes */
            printf("\n");
            display_assignments(editing_assignment, 1);

            printf("\nDo you want to continue editing or return to menu?");
            printf("\n\n  A - Continue editing");
            printf(  "\n  B - Return to menu");
            printf("\n\n >> ");
            scanf ("%2s", continue_str); 
         
            if(toupper(continue_str[0]) == 'B')
            {
               user_choice[0] = 'E';
            }
         }
         else
         {
            user_choice[0] = 'E';
         }
      }
   }

   FILE *p_file = fopen(ASGMT_FILE_NAME, "w");

   /* Save every assignment */
   assignment *p_assignments;
   for (p_assignments = assignment_array; (p_assignments - assignment_array) < array_length; p_assignments++)
   {
      if (p_assignments->total_points > 0 || p_assignments->earned_points > 0)
      {
         save_file_assignment(*p_assignments);
      }
   }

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

/******************************************************************************/
/* Sort                                                                       */
/******************************************************************************/

void       quicksort (assignment *low, assignment *high, compare_function *compars, int cmplen);
assignment *partition(assignment *low, assignment *high, compare_function *compars, int cmplen);
void       swap      (assignment *a1,  assignment *a2);
int        compare   (assignment *a1,  assignment *a2,   compare_function *compars, int cmplen);

void sort(assignment *array, int number_elements, compare_function *compars, int cmplen)
{
   /* Quicksort the array */
   quicksort(array, array + number_elements - 1, compars, cmplen);
}

void quicksort(assignment *low, assignment *high, compare_function *compars, int cmplen)
{
   /* Keep recursing when low pointer is lower than high pointer */
   if (low < high)
   {
      /* Get the pivot */
      assignment *pivot = partition(low, high, compars, cmplen);

      /* Recursively sort to the left and the right of the pivot */
      quicksort(low, pivot - 1, compars, cmplen);
      quicksort(pivot + 1, high, compars, cmplen);
   }
}

assignment *partition(assignment *low, assignment *high, compare_function *compars, int cmplen)
{
   assignment *i = low;
   for (assignment *j = low; j < high; j++)
      /* Swap elements if value of j compares less than value of high */
      if (compare(j, high, compars, cmplen) <= 0)
         swap(i++, j);

   /* Swap the pivot to its sorted position */
   swap(i, high);
   return i;
}

void swap(assignment *a1, assignment *a2)
{
   assignment temp;
   temp = *a1;
   *a1  = *a2;
   *a2  = temp;
}

int compare(assignment *a1, assignment *a2, compare_function *compars, int cmplen)
{
   int result = 0; /* Store compare result */

   /* Loop processing compare functions until non-zero result or functions exhausted */
   for (compare_function *p = compars; result == 0 && (*p) != NULL && p - compars < cmplen; p++)
      result = (*p)(a1, a2);
   result = result != 0 ? result : idcmp(a1, a2);
   
   return result;
}

/******************************************************************************/
/* Compare functions                                                          */
/******************************************************************************/

int idcmp(assignment *a1, assignment *a2)
{
   /* Compare id */
   return a1->id - a2->id;
}

int namecmp(assignment *a1, assignment *a2)
{
   /* Compare name */
   return strcmp(a1->name, a2->name);
}

int datecmp(assignment *a1, assignment *a2)
{
   int result; /* Store compare result */

   /* Compare month first and if zero then compare day */
   return (result = a1->completion_date.month - a2->completion_date.month) != 0 ? 
           result : a1->completion_date.day   - a2->completion_date.day;
}

int gradecmp(assignment *a1, assignment *a2)
{
   /* Compare grade */
   return a1->earned_points - a2->earned_points;
}

int pointvaluecmp(assignment *a1, assignment *a2)
{
   /* Compare point value */
   return a1->total_points - a2->total_points;
}

int gradepcmp(assignment *a1, assignment *a2)
{
   float grade1 = a1->earned_points / a1->total_points; /* Grade percent for first assignment */
   float grade2 = a2->earned_points / a2->total_points; /* Grade percent for second assignment */

   /* Compare grade percent */
   return grade1 < grade2 ? -1 : grade1 > grade2 ? 1 : 0;
}
