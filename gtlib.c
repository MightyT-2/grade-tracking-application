#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "gtlib.h"

#define ASGMT_FILE_NAME "assignments.bin"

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



/******************************************************************************/
/* File management functions                                                  */
/******************************************************************************/
/* Save a new assignment to the file. Returns whether the save was successful. */
int save_file_assignments(assignment new_assignment)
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
   assignment *p_asgmt;           /* Points to every assignment in the list */

   if (number_assignments == 0)
   {
      return NULL;
   }


   /* Allocate memory for the list of assignments */
   number_assignments = count_assignments();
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