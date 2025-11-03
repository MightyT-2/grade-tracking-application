#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "gtlib.h"

#define ASGMT_FILE_NAME     "save-files/assignments.bin"
#define TGT_GRADE_FILE_NAME "save-files/target-grade.bin"
#define COLOR_RED     "\x1b[31m"
#define COLOR_GREEN   "\x1b[32m"
#define COLOR_ORANGE  "\x1b[33m"
#define COLOR_BLUE    "\x1b[34m"
#define COLOR_RESET   "\x1b[0m"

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

assignment get_assignment()
{
   assignment assignment; /* Local assignment variable */
   char buffer[20];

   /* Prompt the user for the assignment name */
   printf("Please enter the following information:\n");
   printf(     "\tAssignment Name: ");
   trim_spaces(fgets(assignment.name, sizeof(assignment.name), stdin));

   /* Prompt and receive the completion month number */
   printf(     "\tCompletion Month (number, not name): ");
   sscanf(fgets(buffer, sizeof(buffer), stdin), "%d", &assignment.completion_date.month);

   /* Prompt and receive the completion day number */
   printf(     "\tCompletion Date: ");
   sscanf(fgets(buffer, sizeof(buffer), stdin), "%d", &assignment.completion_date.day);

   /* Prompt and receive the assignment value in points */
   printf(     "\tTotal Points of the Assignment: ");
   sscanf(fgets(buffer, sizeof(buffer), stdin), "%f", &assignment.total_points);

   /* Prompt and receive the points earned on the assignment */
   printf(     "\tPoints Earned on the Assignment (negative if uncompleted): ");
   sscanf(fgets(buffer, sizeof(buffer), stdin), "%f", &assignment.earned_points);

   /* Mark whether the assignment was completed */
   if (assignment.earned_points < 0.0f) {

      assignment.completed = 0;
      assignment.earned_points = 0.0f;
   }

   /* Return the assignment to the calling function */
   return assignment;
}

/* Remove leading and trailing spaces from a string                           */
char *trim_spaces(char *p_name) {
   char *start = p_name;
   char *end;

   /* Skip leading spaces                                                     */
   while (isspace((unsigned char)*start))
   {
      start++;
   }

   /* If all characters are spaces, make it an empty string                   */
   if (*start == '\0') 
   {
      *p_name = '\0';\
   }
   else
   {
      /* Find the end of the string                                              */
      end = start + strlen(start) - 1;
      while (end > start && isspace((unsigned char)*end))
      {
         end--;
      }
   
      /* Create a new null terminator                                            */
      *(end + 1) = '\0';
   
      /* Move nonspaces to the beginning of the string                           */
      memmove(p_name, start, end - start + 2);
   }

   return p_name;
}

void display_assignments(assignment *array_start, int number_elements)
{
   assignment *p_assignment;   /* Assignment being printed */
   char        completed[4];   /* String indicating completion status */
   char        date_str[10];   /* Date in string form */
   char        *current_color; /* Current color based on grade */
   int         current_id = 1;
   float       current_grade;

   printf("\n-------------------------------------------------------------------------------------");
   printf("\n| ID | Date  | Name                           | Score                   | Completed |");
   printf("\n-------------------------------------------------------------------------------------");

   for (p_assignment = array_start; p_assignment - array_start < number_elements; p_assignment++)
   {
      /* Assign IDs before displaying */
      p_assignment->id = current_id++;

      /* Display yes or no based on completed flag */
      if (p_assignment->completed == 0) {
         strcpy(completed, "No");
      }
      else {
         strcpy(completed, "Yes");
      }

      /* Determine color of grade record */
      if (((p_assignment->earned_points / p_assignment->total_points) * 100) >= 90.0) {      /* A */
         current_color = COLOR_GREEN;
      } 
      else if (((p_assignment->earned_points / p_assignment->total_points) * 100) >= 80.0) { /* B */
         current_color = COLOR_BLUE;
      }
      else if (((p_assignment->earned_points / p_assignment->total_points) * 100) >= 70.0) { /* C */
         current_color = COLOR_RESET;
      }
      else if (((p_assignment->earned_points / p_assignment->total_points) * 100) >= 60.0) { /* D */
         current_color = COLOR_ORANGE;
      }
      else {
         current_color = COLOR_RED;
      }
      
      /* Create date string */
      snprintf(date_str, sizeof(date_str), "%02d/%02d", p_assignment->completion_date.month, p_assignment->completion_date.day);

      /* Avoid dividing by zero */
      if(p_assignment->total_points <= 0.0) {

         current_grade = 0;
      }
      else {
         
         current_grade = (p_assignment->earned_points / p_assignment->total_points) * 100;
      }

      /* Print the assignment rows */
      printf("\n| %s%2d%s | %s%5s%s | %s%-30s%s | %s%-6.2f/%-6.2f (%6.2f%%)%s | %s%-3s%s       |",
       current_color, p_assignment->id,   COLOR_RESET,  /* ID */
       current_color, date_str,           COLOR_RESET,  /* Date */
       current_color, p_assignment->name, COLOR_RESET,  /* Name */
       current_color, p_assignment->earned_points, p_assignment->total_points,
          current_grade, COLOR_RESET,                   /* Score */
       current_color, completed,          COLOR_RESET); /* Completed */
   }

   printf("\n-------------------------------------------------------------------------------------\n\n");
}

/******************************************************************************/
/******************************************************************************/
void list_assignments()
{
   char buffer[10];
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

   if (count_assignments() < 1)
   {
      printf("\nYou have no saved assignments.\n");
      return;
   }
      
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
      sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &list_selection);
      list_selection = tolower(list_selection);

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
      sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &list_selection);
      list_selection = tolower(list_selection);
      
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
   }
   
   free(p_assignments);
   free(p_assignments_completed);
   free(p_assignments_not_completed);
}

/******************************************************************************/
/* File management functions                                                  */
/******************************************************************************/
/* Save a new assignment to the file. Returns whether the save was successful.*/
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

   /* Add the new assignment                                                  */
   save_success = fwrite(&new_assignment, sizeof(assignment), 1, asgmt_file);

   /* Close the file and return the success flag                              */
   fclose(asgmt_file);
   return save_success == 1;
}

/* Get the number of assignments being stored in the file                     */
int count_assignments()
{
   FILE *asgmt_file;        /* Points to assignments save file                */
   long file_size;          /* Length of the save file                        */
   int  number_assignments; /* Number of assignments in the file              */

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

/* Returns a pointer to a new array containing all assignments from the file  */
assignment *get_file_assignments()
{
   FILE       *asgmt_file;        /* Points to assignments save file          */
   int        number_assignments; /* Number of assignments in the file        */
   assignment *p_assignments;     /* Points to the list of assignments        */

   number_assignments = count_assignments();

   if (number_assignments == 0)
   {
      return NULL;
   }

   /* Allocate memory for the list of assignments                             */
   if ((p_assignments = (assignment*)malloc((number_assignments * sizeof(assignment)))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the assignment list.");
      printf(  "         Program is aborting.");
      exit  (1);
   }

   /* Load the data from the file into the assignments list                   */
   asgmt_file = fopen(ASGMT_FILE_NAME, "rb");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", ASGMT_FILE_NAME);
      exit  (1);
   }
   fread (p_assignments, sizeof(assignment), number_assignments, asgmt_file);
   fclose(asgmt_file);
   return p_assignments;
}

/* Delete an assignment of a given name from the file. Returns whether the    */
/* deletion was successful.                                                   */
int delete_assignment(char *p_assignment_name)
{
   FILE       *asgmt_file;        /* Points to assignments save file          */
   FILE       *temp_asgmt_file;   /* Temporary assignment file                */
   int        delete_success = 1; /* Tells if the deletion was successful     */
   int        number_deleted = 0; /* Number of assignments deleted            */
   assignment asgmt;              /* Each assignment in the file              */
   char       temp_file_name[] = "temp-assignments.bin";
                                  /* Name of the temporary file               */

   /* Open the assignment save file in read mode and the temporary file in    */
   /* write mode                                                              */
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


/******************************************************************************/
/* Target grade management functions                                          */
/******************************************************************************/
/* Get the user's target grade and save it into a file                        */
int set_target_grade()
{
   float target_grade;     /* The user's target grade                         */
   FILE  *tgt_grade_file;  /* Points to the file storing the target grade     */
   int   success_flag = 0; /* Tells if the target grade was saved successfully*/
   char  buffer[20];       /* Input buffer */

   printf("\n\nEnter your target class grade percentage: ");
   sscanf(fgets(buffer, sizeof(buffer), stdin), "%f", &target_grade);
   tgt_grade_file = fopen(TGT_GRADE_FILE_NAME, "wb");
   if (tgt_grade_file == NULL)
   {
      printf("\n\nERROR: Error writing to %s. Program aborting.", TGT_GRADE_FILE_NAME);
      exit  (1);
   }
   success_flag = fwrite(&target_grade, sizeof(float), 1, tgt_grade_file);
   fclose(tgt_grade_file);
   return success_flag;
}

/* Get the user's target grade percentage                                     */
float get_target_grade()
{
   float target_grade;     /* The user's target grade                         */
   FILE  *tgt_grade_file;  /* Points to the file storing the target grade     */

   tgt_grade_file = fopen(TGT_GRADE_FILE_NAME, "rb");
   fread(&target_grade, sizeof(float), 1, tgt_grade_file);

   return target_grade;
}

/* Calculate the number of points needed to achieve the target grade          */
void calculate_points_needed()
{
   char  menu_selection;    /* Any of the user's menu selections              */
   int   asgmt_id;          /* ID of the assignment in question               */
   int   invalid_input = 1; /* Tells whether the user gave a valid answer     */
   float asgmt_point_value; /* Number of points the assigment is worth        */
   float points_remaining;  /* Number of points remaining in the class        */
   float points_needed;     /* Number of points needed for the target grade   */
   float current_total;     /* Number of points achieved in the class so far  */
   float current_possible;  /* Number of possible points in the class so far  */
   char  buffer[20];        /* Input buffer */

   assignment target_assignment;
   assignment *p_assignments = get_file_assignments(); 
                            /* Points to the list of assignments              */
   int        number_asgmts  = count_assignments();
                            /* Number of saved assignments                    */
   float      target_grade   = get_target_grade() / 100.0f;
                            /* Student's grade goal as a decimal              */

   /* Calculate the number of points possible and points achieved so far      */
   current_total    = get_all_points_received(p_assignments, number_asgmts);
   current_possible = get_all_points_possible(p_assignments, number_asgmts);

   printf("\n\nWhich points would you like to calculate for the target grade?");
   printf(  "\n  A - Points needed for one assignment");
   printf(  "\n  B - Points needed for the rest of the class.");
   printf(  "\n  >> ");
   sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &menu_selection);
   menu_selection = toupper(menu_selection);
   switch (menu_selection)
   {
   case 'A':
      /* Calculate the points needed for one assignment                    */
      /* Loop until the user gives a valid answer                          */
      printf("\nHave you already saved the assignment? (Y/N)");
      do
      {
         printf("\n  >> ");
         sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &menu_selection);
         menu_selection = toupper(menu_selection);
         if (menu_selection == 'Y')
         {
            /* Use an existing assignment                                  */
            invalid_input = 0;
            /* Check that there are existing assignments                   */
            if (number_asgmts > 0)
            {
               display_assignments(p_assignments, number_asgmts);
               /* Loop until the user gives a valid ID number              */
               do
               {
                  printf(  "Please enter the ID of the assignment you wish to use.");
                  printf("\n  >> ");
                  sscanf(fgets(buffer, sizeof(buffer), stdin), "%d", &asgmt_id);
                  target_assignment = get_assignment_by_id(asgmt_id, p_assignments, 
                                                                  number_asgmts);
                  if (target_assignment.id < 0)
                  {
                     printf("There is no assignment with the id %d.", asgmt_id);
                  }
                  else
                  {
                     asgmt_point_value = target_assignment.total_points;
                  }
               } while (target_assignment.id < 0);
            }
            /* If there are no existing assignments, say so                */
            else
            {
               printf("There are no existing assignments.");
            }
            asgmt_point_value = target_assignment.total_points;
         }
         else if (menu_selection == 'N')
         {
            /* Use an unsaved assignment                                   */
            invalid_input = 0;
            printf(  "Enter the number of points the assignment is worth.");
            printf("\n  >> ");
            sscanf(fgets(buffer, sizeof(buffer), stdin), "%f", &asgmt_point_value);
         }
         else
         {
            printf("Invalid: Please enter either \"Y\" or \"N\".");
         }
      } while (invalid_input);

      /* Calculate and print the number of points needed for this          */
      /* assignment to achieve the target grade                            */
      points_needed = (target_grade * (current_possible + asgmt_point_value))
                                                               - current_total;
      printf("\nIn order to maintain your target grade of %.2f, you will need", 
                                                         get_target_grade());
      printf("\nto get %.2f points (%.2f%%) on this assignment.", 
                  points_needed, (points_needed / asgmt_point_value) * 100.0f);
      break;
   case 'B':
      /* Calculate the points needed for all remaining assignments         */
      printf("\nHave you already entered all uncompleted assignments? (Y/N)");
      do
      {
         printf("\n  >> ");
         sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &menu_selection);
         menu_selection = toupper(menu_selection);
         if (menu_selection == 'Y')
         {
            /* Use all existing uncompleted assignments                    */
            invalid_input = 0;
            points_remaining = calculate_uncompleted_points(p_assignments, 
                                                            number_asgmts);
         }
         else if (menu_selection == 'N')
         {
            /* Manually input the remaining point in the class             */
            invalid_input = 0;
            printf("\nEnter the number of points remaining in the class.");
            printf("\n  >> ");
            sscanf(fgets(buffer, sizeof(buffer), stdin), "%f", &points_remaining);
         }
         else
         {
            printf("Invalid: Please enter either \"Y\" or \"N\".");
         }
      } while (invalid_input);

      /* Calculate and return the number of points needed for the rest of  */
      /* the semester to achieve the target grade                          */
      points_needed = (target_grade * (current_possible + points_remaining))
                                                               - current_total;
      printf("\nIn order to maintain your target grade of %.2f, you will need", 
                                                         get_target_grade());
      printf("\nto get %.2f points (%.2f%%) over all remaining assignments.",
                  points_needed, (points_needed / points_remaining) * 100.0f);
      break;
   default:
      /* $ Loop */;
   }
}

/* Get the index of an assignment with the given ID. If there is no matching  */
/* assignment, return an assignment with index -1.                            */
assignment get_assignment_by_id(int id, assignment *p_assignments, 
                                                            int num_assignments)
{
   int        asgmt_index;       /* Index of each assignment                  */
   assignment target_assignment; /* Assignment being searched                 */

   for (asgmt_index = 0; asgmt_index < num_assignments; asgmt_index++)
   {
      if (id == p_assignments[asgmt_index].id)
      {
         return p_assignments[asgmt_index];
      }
   }
   target_assignment.id = -1;
   return target_assignment;
}

/* Get the total number of points received so far in the class                */
float get_all_points_received(assignment *p_assignments, int num_assignments)
{
   float points_received;
   int   asgmt_index;

   for (asgmt_index = 0; asgmt_index < num_assignments; asgmt_index++)
   {
      if (p_assignments[asgmt_index].completed == 1)
      {
         points_received += p_assignments[asgmt_index].earned_points;
      }
   }
   return points_received;
}

/* Get the total number of points available in the class so far               */
float get_all_points_possible(assignment *p_assignments, int num_assignments)
{
   float possible_points;
   int   asgmt_index;

   for (asgmt_index = 0; asgmt_index < num_assignments; asgmt_index++)
   {
      if (p_assignments[asgmt_index].completed == 1)
      {
         possible_points += p_assignments[asgmt_index].total_points;
      }
   }
   return possible_points;
}

/* Calculate the number of points available in uncompleted assignments        */
float calculate_uncompleted_points(assignment *p_assignments, int num_assignments)
{
   float uncompleted_points = 0.0f; /* Number of uncompleted points           */
   int   asgmt_index;               /* Index of each assignment               */

   for (asgmt_index = 0; asgmt_index < num_assignments; asgmt_index++)
   {
      if (p_assignments[asgmt_index].completed)
      {
         uncompleted_points += p_assignments[asgmt_index].total_points;
      }
   }
   return uncompleted_points;
}


void edit_assignments()
{
   char       user_choice = 'A';
   char       continue_str = 'B';
   char       assignment_name[31];
   char       new_name[31];
   char       completion_status;
   float      new_earned_points;
   float      new_total_points;
   date       new_completion_date;        
   assignment *editing_assignment;
   assignment *assignment_array;
   int        array_length;
   int        assignment_found = 0;
   int        prompt_to_continue = 1;
   char       buffer[20];
   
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
      trim_spaces(fgets(assignment_name, sizeof(assignment_name), stdin));
      editing_assignment = assignment_array;
      while ((editing_assignment - assignment_array) < array_length &&
            strcmp(editing_assignment->name, assignment_name) != 0)
      {
         editing_assignment++;
      }

      if ((editing_assignment - assignment_array) < array_length)
      {
         assignment_found = 1;
         display_assignments(editing_assignment, 1);
      }
      else
      {
         assignment_found = 0;
      }

   } while (assignment_found == 0);

   /* Jonathan's assignment tester function */
   while (user_choice != 'H')
   {
      printf(  "\nHow would you like to edit the assignment?");
      printf("\n\n  A - Change the name");
      printf(  "\n  B - Change the completion date");
      printf(  "\n  C - Change the earned points");
      printf(  "\n  D - Change the total points");
      printf(  "\n  E - Change the completed status");
      printf(  "\n  F - Display assignment");
      printf(  "\n  G - Delete assignment");
      printf(  "\n  H - Stop Editing");
      printf("\n\n >> ");
      sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &user_choice);
      user_choice = toupper(user_choice);
      if (user_choice == 'A')
      {
         printf("\nEnter the new assignment name (Enter \"cancel\" to cancel): ");
         trim_spaces(fgets(new_name, sizeof(new_name), stdin));
         if (strcmp(new_name, "cancel") != 0)
         {
            edit_name(editing_assignment, new_name);
            strcpy(assignment_name, new_name);
            printf("\nSuccess! The name was changed.");
         }
      }
      else if (user_choice == 'B')
      {
         printf(  "\nEnter the new assignment completion date: ");
         printf("\n\n - Enter the new month: ");
         sscanf(fgets(buffer, sizeof(buffer), stdin), "%d", &new_completion_date.month);
         printf(    " - Enter the new day: ");
         sscanf(fgets(buffer, sizeof(buffer), stdin), "%d", &new_completion_date.day);
         edit_completion_date(editing_assignment, new_completion_date);
      }
      else if (user_choice == 'C')
      {
         printf("\nEnter the new assignment earned points: ");
         sscanf(fgets(buffer, sizeof(buffer), stdin), "%f", &new_earned_points);
         /* editing_assignment = Jonathan's getter function */
         edit_earned_points(editing_assignment, new_earned_points);
      }
      else if (user_choice == 'D')
      {
         printf("\nEnter the new assignment total points: ");
         sscanf(fgets(buffer, sizeof(buffer), stdin), "%f", &new_total_points);
         /* editing_assignment = Jonathan's getter function */
         edit_total_points(editing_assignment, new_total_points);
      }
      else if (user_choice == 'E')
      {
         printf("\nHas this assignment been completed? (Y/N): ");
         sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &completion_status);
         completion_status = toupper(completion_status);
         if (completion_status == 'Y')
         {
            editing_assignment->completed = 1;
         }
         else if (completion_status == 'N')
         {
            editing_assignment->completed = 0;
         }
      }
      else if (user_choice == 'F')
      {
         display_assignments(editing_assignment, 1);
      }
      else if (user_choice == 'G')
      {
         printf("\nAre you sure you want to delete the assignment? (Y/N): ");
         char choice;
         sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &choice);
         choice = toupper(choice);
         if (choice == 'Y')
         {
            delete_assignment(editing_assignment->name);
            printf("\nAssignment deleted successfully.\n");
         }
         else
         {
            printf("\nDeletion canceled\n");
         }
      }
      else if (user_choice == 'H')
      {
         prompt_to_continue = 0;
      }

      if(prompt_to_continue == 1)
      {
         if(user_choice != 'G')
         {
            if(user_choice != 'F') /* Don't redisplay assignment after it was displayed */
            {
               /* Display the edited assignment for the user to see changes */
               printf("\n");
               display_assignments(editing_assignment, 1);
            }

            printf("\nDo you want to continue editing or return to menu?");
            printf("\n\n  A - Continue editing");
            printf(  "\n  B - Return to menu");
            printf("\n\n >> ");
            sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", &continue_str);
            continue_str = toupper(continue_str);
         
            /* Change choice to exit value to exit loop if return was selected */
            if(continue_str == 'B')
            {
               user_choice = 'H';
            }
         }
         else
         {
            user_choice = 'H';
         }
      }

   }
   
   free(assignment_array);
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

void       quicksort (assignment *p_low,         assignment *p_high,        compare_function *p_compars, int cmplen);
assignment *partition(assignment *p_low,         assignment *p_high,        compare_function *p_compars, int cmplen);
void       swap      (assignment *p_assignment1, assignment *p_assignment2);
int        compare   (assignment *p_assignment1, assignment *p_assignment2, compare_function *p_compars, int cmplen);

void sort(assignment *p_array, int number_elements, compare_function *p_compars, int cmplen)
{
   /* Quicksort the array */
   quicksort(p_array, p_array + number_elements - 1, p_compars, cmplen);
}

void quicksort(assignment *p_low, assignment *p_high, compare_function *p_compars, int cmplen)
{
   /* Keep recursing when low bound is less than high bound */
   if (p_low < p_high)
   {
      /* Get the pivot */
      assignment *p_pivot = partition(p_low, p_high, p_compars, cmplen);

      /* Recursively sort to the left and the right of the pivot */
      quicksort(p_low, p_pivot - 1, p_compars, cmplen);
      quicksort(p_pivot + 1, p_high, p_compars, cmplen);
   }
}

assignment *partition(assignment *p_low, assignment *p_high, compare_function *p_compars, int cmplen)
{
   assignment *p_left = p_low;
   for (assignment *p_right = p_low; p_right < p_high; p_right++)
      /* Swap elements if value of j compares less than value of high */
      if (compare(p_right, p_high, p_compars, cmplen) <= 0)
         swap(p_left++, p_right);

   /* Swap the pivot to its sorted position */
   swap(p_left, p_high);
   return p_left;
}

void swap(assignment *p_assignment1, assignment *p_assignment2)
{
   assignment temp;
   temp            = *p_assignment1;
   *p_assignment1  = *p_assignment2;
   *p_assignment2  = temp;
}

int compare(assignment *p_assignment1, assignment *p_assignment2, compare_function *p_compars, int cmplen)
{
   int result = 0; /* Store compare result */

   /* Loop processing compare functions until non-zero result or functions exhausted */
   for (compare_function *p_function = p_compars; result == 0 && (*p_function) != NULL && p_function - p_compars < cmplen; p_function++)
      result = (*p_function)(p_assignment1, p_assignment2);
   
   return result;
}

/******************************************************************************/
/* Compare functions                                                          */
/******************************************************************************/

int idcmp(assignment *p_assignment1, assignment *p_assignment2)
{
   /* Compare id */
   return p_assignment1->id - p_assignment2->id;
}

int namecmp(assignment *p_assignment1, assignment *p_assignment2)
{
   /* Compare name */
   return strcmp(p_assignment1->name, p_assignment2->name);
}

int datecmp(assignment *p_assignment1, assignment *p_assignment2)
{
   int result; /* Store compare result */

   /* Compare month first and if zero then compare day */
   return (result = p_assignment1->completion_date.month - p_assignment2->completion_date.month) != 0 ? 
           result : p_assignment1->completion_date.day   - p_assignment2->completion_date.day;
}

int gradecmp(assignment *p_assignment1, assignment *p_assignment2)
{
   /* Compare grade */
   return p_assignment1->earned_points - p_assignment2->earned_points;
}

int pointvaluecmp(assignment *p_assignment1, assignment *p_assignment2)
{
   /* Compare point value */
   return p_assignment1->total_points - p_assignment2->total_points;
}

int gradepcmp(assignment *p_assignment1, assignment *p_assignment2)
{
   float grade1 = p_assignment1->earned_points / p_assignment1->total_points; /* Grade percent for first assignment */
   float grade2 = p_assignment2->earned_points / p_assignment2->total_points; /* Grade percent for second assignment */

   /* Compare grade percent */
   return grade1 < grade2 ? -1 : grade1 > grade2 ? 1 : 0;
}

assignment *assignment_filter(assignment *p_assignment_array, int array_length, int is_complete, int *filtered_count)
{
   assignment *p_current_assignment;
   assignment *p_filtered_assignment_array;
   assignment *p_current_filtered_assignment;
   int        *p_filter_array;
   int        *p_current_filter;

   /* Allocate memory for the list of assignments                             */
   if ((p_filter_array = (int *)malloc((array_length * sizeof(int)))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the assignment filter.");
      printf(  "         Program is aborting.");
      exit  (1);
   }
   
   /* Get the filtered assignments                                            */
   p_current_filter = p_filter_array;
   for (p_current_assignment = p_assignment_array;
        p_current_assignment - p_assignment_array < array_length;
        p_current_assignment++, p_current_filter++)
   {
      *p_current_filter = p_current_assignment->completed == is_complete;
      if (p_current_assignment->completed == is_complete)
         (*filtered_count)++;
   }
   
   /* Allocate memory for the list of assignments                             */
   if ((p_filtered_assignment_array = (assignment *)malloc(((*filtered_count) * sizeof(assignment)))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the filtered assignments.");
      printf(  "         Program is aborting.");
      exit  (1);
   }
   
   p_current_filtered_assignment = p_filtered_assignment_array;
   
   /* Get the filtered assignments                                            */
   for (p_current_assignment = p_assignment_array, p_current_filter = p_filter_array;
        p_current_assignment - p_assignment_array < array_length;
        p_current_assignment++, p_current_filter++)
   {
      {
      if (*p_current_filter)
      {
         *p_current_filtered_assignment = *p_current_assignment;
         p_current_filtered_assignment++;
      }
      }
   }

   free(p_filter_array);

   /* Return filtered assignment list                                         */
   return p_filtered_assignment_array;
}

void calculate_current_grade()
{
   int number_assignments;
   assignment *assignment_array;
   float total_earned = 0.0f;
   float total_possible = 0.0f;
   float percentage;

   number_assignments = count_assignments();

   if (number_assignments == 0)
   {
      printf("\nNo assignments found. Please add assignments first.\n");
      return;
   }

   assignment_array = get_file_assignments();
   if (assignment_array == NULL)
   {
      printf("\nAn Error has occured.\n");
      return;
   }

   /* Sum all earned and total points */
   for (int i = 0; i < number_assignments; i++)
   {
      total_earned  += assignment_array[i].earned_points;
      total_possible += assignment_array[i].total_points;
   }

   if (total_possible <= 0.0f)
   {
      printf("\nERROR: Total possible points are zero. Cannot calculate grade.\n");
      free(assignment_array);
      return;
   }

   /* Calculate percentage */
   percentage = (total_earned / total_possible) * 100.0f;

   /* Display results */
   printf("\n Total Earned Points : %.2f", total_earned);
   printf("\n Total Possible Points : %.2f", total_possible);
   printf("\n Current Grade : %.2f \n\n", percentage);

   free(assignment_array);

   return;
}
