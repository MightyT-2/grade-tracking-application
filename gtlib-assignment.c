#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

/******************************************************************************/
/*                             Create an assignment                           */
/******************************************************************************/
assignment create_assignment(int   id,            int   month, 
                             int   day,           char  *name, 
                             float earned_points, float total_points)
{
   assignment assignment; /* The newly created assignment                     */

   assignment.id                    = id;
   assignment.completion_date.month = month;
   assignment.completion_date.day   = day;
   strncpy(assignment.name, name, sizeof(assignment.name));
   assignment.earned_points         = earned_points;
   assignment.total_points          = total_points;

   return assignment;
}

/******************************************************************************/
/*                       Get an assignment from the user                      */
/******************************************************************************/
assignment get_assignment()
{
   assignment assignment;  /* An assignment                                   */
   int        input_valid, /* Whether the input is valid                      */
              max_day;     /* Max days in selected month                      */

   /* Prompt the user for the assignment name                                 */
   printf("\nPlease enter the following information:\n");
   printf("    Assignment Name: ");
   get_string(assignment.name, sizeof(assignment.name));

   /* Prompt and receive the completion month number                          */
   do
   {
      printf("    Month of Completion Date (number, not name): ");
      if ((input_valid = get_int(&assignment.completion_date.month)))
      {
         if (!(input_valid = assignment.completion_date.month >  0 && 
                             assignment.completion_date.month <= 12))
            printf("    Invalid month: Expected between 1 and 12.\n");
      }
      else
         printf("    Invalid number.\n");
   }
   while (!input_valid);

   /* Prompt and receive the completion day number                            */
   max_day = assignment.completion_date.month == 2 ? 29 : strchr("\x04\x06\x09\x0B", 
      assignment.completion_date.month) != NULL ? 30 : 31;
   do
   {
      printf("    Day of Completion Date: ");
      if ((input_valid = get_int(&assignment.completion_date.day)))
      {
         if (!(input_valid = assignment.completion_date.day  > 0 && 
                             assignment.completion_date.day <= max_day))
            printf("    Invalid day: Expected between 1 and %d.\n", max_day);
      }
      else
         printf("    Invalid number.\n");
   }
   while (!input_valid);

   /* Prompt and receive the assignment value in points                       */
   do
   {
      printf("    Total Points of the Assignment: ");
      if ((input_valid = get_float(&assignment.total_points)))
      {
         if (!(input_valid = assignment.total_points > 0.0f))
            printf("    Total points must be greater than 0.\n");
      }
      else
         printf("    Invalid number.\n");
   }
   while (!input_valid);

   /* Prompt and receive the points earned on the assignment                  */
   do
   {
      printf("    Points Earned on the Assignment (negative if uncompleted): ");
      if (!(input_valid = get_float(&assignment.earned_points)))
         printf("    Invalid number.\n");
   }
   while (!input_valid);

   /* Mark whether the assignment was completed                               */
   assignment.completed = assignment.earned_points >= 0;
   if (!assignment.completed)
      assignment.earned_points = 0.0f;

   /* Return the assignment to the calling function                           */
   return assignment;
}

/******************************************************************************/
/*                      Display all assignments in a list                     */
/******************************************************************************/
void display_assignments(assignment *p_assignments, int number_elements, int reassign_ids)
{
   assignment *p_assignment;  /* Assignment being printed                     */
   char       *completed;     /* String indicating completion status          */
   char       date_str[10];   /* Date in string form                          */
   char       *current_color; /* Current color based on grade                 */
   int        current_id = 1; /* Id for each assignment line                  */
   float      current_grade;  /* Percent grade for assignment                 */
   
   printf("\n+----+-------+--------------------------------+-------------------------+-----------+");
   printf("\n| ID | Date  | Name                           | Grade                   | Completed |");
   printf("\n+----+-------+--------------------------------+-------------------------+-----------+");

   for (p_assignment = p_assignments; p_assignment - p_assignments < number_elements; p_assignment++)
   {
      /* Assign IDs before displaying                                         */
      if (reassign_ids)
         p_assignment->id = current_id++;

      /* Display yes or no based on completed flag                            */
      if (p_assignment->completed == true)
         completed = "Yes";
      else
         completed = "No";

      /* Determine color of grade record                                      */
      if (((p_assignment->earned_points / p_assignment->total_points) * 100.0f) >= 90.0f) /* A */
         current_color = GREEN;
      else
      if (((p_assignment->earned_points / p_assignment->total_points) * 100.0f) >= 80.0f) /* B */
         current_color = BLUE;
      else
      if (((p_assignment->earned_points / p_assignment->total_points) * 100.0f) >= 70.0f) /* C */
         current_color = COLOR_RESET;
      else
      if (((p_assignment->earned_points / p_assignment->total_points) * 100.0f) >= 60.0f) /* D */
         current_color = ORANGE;
      else
         current_color = RED;
      
      /* Create date string                                                   */
      snprintf(date_str, sizeof(date_str), "%02d/%02d", 
         p_assignment->completion_date.month, p_assignment->completion_date.day);

      /* Avoid dividing by zero                                               */
      if (p_assignment->total_points <= 0.0f)
         current_grade = 0.0f;
      else 
         current_grade = (p_assignment->earned_points / p_assignment->total_points) * 100.0f;

      /* Print the assignment rows                                            */
      printf("\n| %s%2d%s | %s%5s%s | %s%-30s%s | %s%6.2f/%6.2f (%6.2f%%)%s | %s%-3s%s       |",
       current_color, p_assignment->id,   COLOR_RESET,  /* ID */
       current_color, date_str,           COLOR_RESET,  /* Date */
       current_color, p_assignment->name, COLOR_RESET,  /* Name */
       current_color, p_assignment->earned_points, p_assignment->total_points,
          current_grade, COLOR_RESET,                   /* Score */
       current_color, completed,          COLOR_RESET); /* Completed */
   }

   printf("\n+----+-------+--------------------------------+-------------------------+-----------+\n\n");

   return;
}

/**************************************************************************************/
/*                             Manage grades for a course                             */
/**************************************************************************************/
void manage_grades(const char *p_assignments_filename)
{
   char menu_selection; /* Menu option from the user                                  */

   do
   {
      printf("\n\nMake a selection below to manage course assignments and grades:");
      printf("\n\n  A - Create an assignment");
      printf(  "\n  B - Edit an assignment");
      printf(  "\n  C - List assignments");
      printf(  "\n  D - Calculate current course grade");
      printf(  "\n  E - Set course grade target");
      printf(  "\n  F - Determine points needed for course target grade");
      printf(  "\n  G - Return to main menu");
      printf("\n\n >> ");
      get_user_option(&menu_selection);

      switch (menu_selection)
      {
      case 'A':
         /* Prompt and receive assignment name and values                             */
         save_file_assignment(p_assignments_filename, get_assignment());
         printf("\nYay! It saved!");
         printf("\n\n");
         break;

      case 'B':
         /* Edit an existing assignment                                               */
         edit_assignments(p_assignments_filename);
         break;

      case 'C':
         /* List assignments menu                                                     */
         list_assignments(p_assignments_filename);
         break;

      case 'D':
         calculate_current_grade(p_assignments_filename, 1);
         break;

      case 'E':
         /* Set the target grade for the course                                       */
         set_target_grade();
         printf("Target grade is now set to %.2f%%\n", get_target_grade());
         break;

      case 'F':
         /* Determine how many points are needed to achieve the target grade          */
         calculate_points_needed(p_assignments_filename);
         break; 

      case 'G':
         break;
         
      default:
         printf("\nInvalid menu option.");
      }
   }
   while (menu_selection != 'G');

   return;
}

/**************************************************************************************/
/*                List sorted and/or filtered assignments in a course                 */
/**************************************************************************************/
void list_assignments(const char *p_assignments_filename)
{
   char             list_selection;               /* The list option from the user    */
   compare_function compars[2];                   /* Array of compare functions       */
   int              cmplen = 0;                   /* Length of compare function array */
   char             selected[] = {'\0', '\0'};    /* Already selected sort parameters */
   assignment       *p_assignments;               /* Array of assignments             */
   assignment       *p_filtered_assignments;      /* Filtered array of assignments    */
   int              num_assignments;              /* Assignments in original array    */
   int              num_filtered_assignments = 0; /* Assignments in filtered array    */
   int              input_valid;                  /* User input validation flag       */

   /* Return if there are no assignments to list                                      */
   num_assignments = count_assignments(p_assignments_filename);
   if (num_assignments < 1)
   {
      printf("\nYou have no saved assignments.\n");
      return;
   }
   
   p_assignments = get_file_assignments(p_assignments_filename);
   do
   {
      printf("\n\nHow would you like to filter the assignments?");
      printf("\n\n  A - No Filter");
      printf(  "\n  B - Completed");
      printf(  "\n  C - Not Completed");
      printf("\n\n >> ");
      get_user_option(&list_selection);

      switch (list_selection)
      {
      case 'A':
         /* Do not filter assignments                                                 */
         p_filtered_assignments = p_assignments;
         num_filtered_assignments = num_assignments;
         break;
      
      case 'B':
         /* Filter assignments by status completed                                    */
         p_filtered_assignments = assignment_filter(p_assignments, num_assignments, 1, 
                                                    &num_filtered_assignments);
         break;

      case 'C':
         /* Filter assingments by status incompleted                                  */
         p_filtered_assignments = assignment_filter(p_assignments, num_assignments, 0,
                                                    &num_filtered_assignments);
         break;

      default:
         printf("\nInvalid menu option.");
      }
   }
   while (strchr("ABC", list_selection) == NULL);
   if (p_filtered_assignments != p_assignments)
      free(p_assignments);
   
   do
   {
      printf(  "\nHow would you like to sort the assignments?");
      printf("\n\n  A - Title");
      printf(  "\n  B - Date");
      printf(  "\n  C - Grade");
      printf(  "\n  D - Point value");
      printf("\n\n >> ");
      get_user_option(&list_selection);

      /* Do not sort by the same parameter twice                                      */
      if (strchr(selected, list_selection) != NULL)
      {
         printf("\nYou already selected this parameter.\n");
         continue;
      }
      
      switch (list_selection)
      {
      case 'A':
         /* Compare by name                                                           */
         compars[cmplen] = namecmp;
         break;
      
      case 'B':
         /* Compare by date                                                           */
         compars[cmplen] = datecmp;
         break;
      
      case 'C':
         /* Compare by grade                                                          */
         compars[cmplen] = gradepcmp;
         break;
      
      case 'D':
         /* Compare by point value                                                    */
         compars[cmplen] = pointvaluecmp;
         break;
      
      default:
         printf("\nInvalid menu option.\n");
         continue;
      }

      selected[cmplen++] = list_selection;
      
      if (cmplen >= 2)
         break;
      
      /* Prompt user to to sort for a second parameter                                */
      do
      {
         printf("\nWould you like to add another sorting parameter? (Y/N): ");
         get_user_option(&list_selection);
         if ((input_valid = strchr("YN", list_selection) != NULL))
            printf("Invalid: Please enter either \"Y\" or \"N\".");
      }
      while (input_valid);
   }
   while (list_selection != 'N');

   /* Sort the array and display the assignments                                       */
   sort(p_filtered_assignments, num_filtered_assignments, compars, cmplen);
   display_assignments(p_filtered_assignments, num_filtered_assignments, true);

   free(p_filtered_assignments);
   return;
}

/**************************************************************************************/
/*                          Edit assignments from a list                              */
/**************************************************************************************/
void edit_assignments(const char *p_assignments_filename)
{
   char       menu_choice; /* The menu choice                */
   char       delete = 'N';
   char       repeat = 'A';        /* Repeat */
   char       new_name[31];        /* The new name of the assignment                  */
   char       completion_status;   /* The completion status                           */
   float      new_earned_points;   /* The new earned points                           */
   float      new_total_points;    /* The new total points                            */
   date       new_completion_date; /* The new completion date of the assignment       */     
   assignment editing_assignment;  /* Used to edit the assignment                     */
   assignment *assignment_array;   /* The list of assignments                         */
   int        array_length;        /* The length of the list of assignments           */
   int        id;                  /* The assignment id                               */
   int        input_valid;         /* Determines whether input is valid               */
   
   assignment_array = get_file_assignments(p_assignments_filename);
   array_length     = count_assignments(p_assignments_filename);

   display_assignments(assignment_array, array_length, false);
   
   do
   {
      printf("\nEnter the id of the assignment you want to edit (Enter 0 to cancel): ");
      if ((input_valid = get_int(&id)))
      {
         if (!(input_valid = id >= 0 && id <= array_length))
            printf("Invalid id.");
      }
      else
         printf("Invalid number.");
   }
   while (!input_valid);

   if (id != 0)
   {
      editing_assignment = get_assignment_by_id(id, assignment_array, array_length);
   
      /* Loop the assignment editing menu                                             */
      do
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
         get_user_option(&menu_choice);
         
         printf("\n");
         switch (menu_choice)
         {
         case 'A':
            printf("Enter the new assignment name (Enter \"cancel\" to cancel): ");
            get_string(new_name, sizeof(new_name));
            if (strcmp(new_name, "cancel") != 0)
            {
               delete_assignment(p_assignments_filename, editing_assignment.id);
               edit_name(&editing_assignment, new_name);
               save_file_assignment(p_assignments_filename, editing_assignment);
               printf("\nSuccess! The name was changed.");
            }
            break;
         
         case 'B':
            printf("Enter the new assignment completion date: ");
            do
            {
               printf("    Enter the new month: ");
               if ((input_valid = get_int(&new_completion_date.month)))
               {
                  if (!(input_valid = (new_completion_date.month > 0 && new_completion_date.month <= 12)))
                     printf("    Invalid month: Expected between 1 and 12.\n");
               }
               else
                  printf("    Invalid number.\n");
            }
            while (!input_valid);
            int max_day = new_completion_date.month == 2 ? 29 : strchr("\x04\x06\x09\x0B", 
               new_completion_date.month) != NULL ? 30 : 31;
            do
            {
               printf("    Enter the new day: ");
               if ((input_valid = get_int(&new_completion_date.day)))
               {
                  if (!(input_valid = (new_completion_date.day > 0 && new_completion_date.day <= max_day)))
                     printf("    Invalid day: Expected between 1 and %d.\n", max_day);
               }
               else
                  printf("    Invalid number.\n");
            }
            while (!input_valid);
            edit_completion_date(&editing_assignment, new_completion_date);
            break;
         
         case 'C':
            do
            {
               printf("Enter the new assignment earned points: ");
               if ((input_valid = get_float(&new_earned_points)))
               {
                  if (!(input_valid = new_earned_points >= 0))
                     printf("Earned points must be non-negative.\n");
               }
               else
                  printf("Invalid number.\n");
            }
            while (!input_valid);
            /* editing_assignment = Jonathan's getter function                        */
            editing_assignment.earned_points = new_earned_points;
            if (!editing_assignment.completed)
               editing_assignment.completed = true;
            break;
         
         case 'D':
            do
            {
               printf("Enter the new assignment total points: ");
               if ((input_valid = get_float(&new_total_points)))
               {
                  if (!(input_valid = new_total_points > 0.0f))
                     printf("Total points must be greater than 0.\n");
               }
               else
                  printf("    Invalid number.\n");
            }
            while (!input_valid);
            /* editing_assignment = Jonathan's getter function                        */
            edit_total_points(&editing_assignment, new_total_points);
            break;
         
         case 'E':
            do
            {
               printf("Has this assignment been completed? (Y/N): ");
               get_user_option(&completion_status);
               
               switch (completion_status)
               {
               case 'Y':
                  editing_assignment.completed = true;
                  break;
               
               case 'N':
                  editing_assignment.completed = false;
                  editing_assignment.earned_points = 0.0f;
                  break;
               
               default:
                  printf("Invalid: Please enter either \"Y\" or \"N\".");
               }
            }
            while(strchr("YN", completion_status) == NULL);
            break;
         
         case 'F':
            display_assignments(&editing_assignment, 1, false);
            break;
         
         case 'G':
            do
            {
               printf("Are you sure you want to delete the assignment? (Y/N): ");
               get_user_option(&delete);
   
               switch (delete)
               {
               case 'Y':
                  delete_assignment(p_assignments_filename, editing_assignment.id);
                  printf("\nAssignment deleted successfully.\n");
                  break;;
      
               case 'N':
                  printf("\nDeletion canceled\n");
                  break;
               
               default:
                  printf("Invalid: Please enter either \"Y\" or \"N\".");
               }
            }
            while (strchr("YN", delete) == NULL);
            break;
         
         case 'H':
            break;
            
         default:
            printf("\nInvalid menu option.\n");
            continue;
         }
         if (strchr("AGH", menu_choice) == NULL) 
                                 /* Renaming and deleting manage saving differently   */
         {
            delete_assignment(p_assignments_filename, editing_assignment.id);
            save_file_assignment(p_assignments_filename, editing_assignment);
         }
   
         if (menu_choice != 'H' && delete != 'Y')
         {
            if (menu_choice != 'F') 
                              /* Don't redisplay assignment after it was displayed    */
            {
               /* Display the edited assignment for the user to see changes           */
               printf("\n");
               display_assignments(&editing_assignment, 1, false);
            }
      
            do
            {
               printf(  "\nDo you want to continue editing or return to manage grades?");
               printf("\n\n  A - Continue editing");
               printf(  "\n  B - Return to manage grades");
               printf("\n\n >> ");
               get_user_option(&repeat);
               if (!(input_valid = strchr("AB", repeat) != NULL))
                  printf("\nInvalid menu option.\n");
            }
            while (!input_valid);
         }
      }
      while (menu_choice != 'H' && delete != 'Y' && repeat != 'A');
   }
   free(assignment_array);
   
   return;
}

/**************************************************************************************/
/*     Save a new assignment to the file. Returns whether the save was successful.    */
/**************************************************************************************/
int save_file_assignment(const char *p_assignments_filename,
                         assignment new_assignment)
{
   FILE *asgmt_file;  /* Points to assignments save file                              */
   int  save_success; /* Tells if the data was successfully added to the file         */
   
   /* Open the assignments save file in append mode                                   */
   asgmt_file = fopen(p_assignments_filename, "ab");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: Error writing to %s. Program aborting.", p_assignments_filename);
      exit  (EXIT_FAILURE);
   }

   /* Add the new assignment                                                          */
   save_success = fwrite(&new_assignment, sizeof(assignment), 1, asgmt_file);

   /* Close the file and return the success flag                                      */
   fclose(asgmt_file);
   return save_success == 1;
}

/**************************************************************************************/
/*                Get the number of assignments being stored in the file              */
/**************************************************************************************/
int count_assignments(const char *p_assignments_filename)
{
   FILE *asgmt_file;        /* Points to assignments save file                        */
   long file_size;          /* Length of the save file                                */
   int  number_assignments; /* Number of assignments in the file                      */

   /* Open the assignments save file in read mode                                     */
   if ((asgmt_file = fopen(p_assignments_filename, "rb")) == NULL)
      return 0;

   /* Count the number of assignments                                                  */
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

/**************************************************************************************/
/*      Returns a pointer to a new array containing all assignments from the file     */
/**************************************************************************************/
assignment *get_file_assignments(const char *p_assignments_filename)
{
   FILE       *asgmt_file;        /* Points to assignments save file                  */
   int        number_assignments; /* Number of assignments in the file                */
   assignment *p_assignments;     /* Points to the list of assignments                */

   number_assignments = count_assignments(p_assignments_filename);

   if (number_assignments == 0)
   {
      return NULL;
   }

   /* Allocate memory for the list of assignments                                     */
   if ((p_assignments = (assignment*)malloc(number_assignments * sizeof(assignment))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the assignment list.");
      printf(    "       Program is aborting.");
      exit  (EXIT_FAILURE);
   }

   /* Load the data from the file into the assignments list                           */
   asgmt_file = fopen(p_assignments_filename, "rb");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", p_assignments_filename);
      exit  (EXIT_FAILURE);
   }
   fread (p_assignments, sizeof(assignment), number_assignments, asgmt_file);
   fclose(asgmt_file);
   return p_assignments;
}

/**************************************************************************************/
/*      Delete an assignment of a given name from the file. Returns whether the       */
/*      deletion was successful.                                                      */
/**************************************************************************************/
int delete_assignment(const char *p_assignments_filename, int assignment_id)
{
   FILE       *asgmt_file;        /* Points to assignments save file                  */
   FILE       *temp_asgmt_file;   /* Temporary assignment file                        */
   int        delete_success = 1; /* Tells if the deletion was successful             */
   int        number_deleted = 0; /* Number of assignments deleted                    */
   assignment asgmt;              /* Each assignment in the file                      */
   char       temp_file_name[] = "temp-assignments.bin";
                                  /* Name of the temporary file                       */

   /* Open the assignment save file in read mode and the temporary file in            */
   /* write mode                                                                      */
   asgmt_file      = fopen(p_assignments_filename, "rb");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", 
         p_assignments_filename);
      exit  (EXIT_FAILURE);
   }
   temp_asgmt_file = fopen(temp_file_name, "wb");
   if (temp_asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", temp_file_name);
      exit  (EXIT_FAILURE);
   }

   /* Loop through the assignments file until the end is reached, copying all         */
   /* assignments except the deleted one into the temporary file                      */
   while (fread(&asgmt, sizeof(assignment), 1, asgmt_file))
   {
      if (asgmt.id != assignment_id)
      {
         delete_success *= fwrite(&asgmt, sizeof(assignment), 1, temp_asgmt_file);
      }
      else
      {
         number_deleted += 1;
      }
   }
   
   fclose(asgmt_file);
   fclose(temp_asgmt_file);

   /* Delete the temporary file */
   remove(p_assignments_filename);
   
   /* Rename the temporary file */
   rename(temp_file_name, p_assignments_filename);
   return delete_success;
   
}

/**************************************************************************************/
/*     Get the index of an assignment with the given ID. If there is no matching      */
/*     assignment, return an assignment with index -1.                                */
/**************************************************************************************/
assignment get_assignment_by_id(int id, assignment *p_assignments, 
                                                            int num_assignments)
{
   int        asgmt_index;       /* Index of each assignment                          */
   assignment target_assignment; /* Assignment being searched                         */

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

/**************************************************************************************/
/*            Get the total number of points received so far in the course            */
/**************************************************************************************/
float get_all_points_received(assignment *p_assignments, int num_assignments)
{
   float points_received = 0.0f;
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

/**************************************************************************************/
/*           Get the total number of points available in the course so far            */
/**************************************************************************************/
float get_all_points_possible(assignment *p_assignments, int num_assignments)
{
   float possible_points = 0.0f;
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

/**************************************************************************************/
/*        Calculate the number of points available in uncompleted assignments         */
/**************************************************************************************/
float calculate_uncompleted_points(assignment *p_assignments, int num_assignments)
{
   float uncompleted_points = 0.0f; /* Number of uncompleted points                   */
   int   asgmt_index;               /* Index of each assignment                       */

   for (asgmt_index = 0; asgmt_index < num_assignments; asgmt_index++)
   {
      if (!(p_assignments[asgmt_index].completed))
      {
         uncompleted_points += p_assignments[asgmt_index].total_points;
      }
   }
   return uncompleted_points;
}

/**************************************************************************************/
/*                          Edit the name of the assignement                          */
/**************************************************************************************/
void edit_name(assignment *p_edit_assignment, const char *new_name)
{
   /* Change the assigment's name.                                                    */
   strncpy(p_edit_assignment->name, new_name, sizeof(p_edit_assignment->name) - 1);
   p_edit_assignment->name[sizeof(p_edit_assignment->name) - 1] = '\0';
   return;
}

/**************************************************************************************/
/*                     Edit the completion date of the assignments                    */
/**************************************************************************************/
void edit_completion_date(assignment *p_edit_assignment, date new_date)
{
   /* Change the assignment's completion date.                                        */
   p_edit_assignment->completion_date.month = new_date.month;
   p_edit_assignment->completion_date.day   = new_date.day;
   return;
}

/**************************************************************************************/
/*                             Edit the earned points                                 */
/**************************************************************************************/
void edit_earned_points(assignment *p_edit_assignment, float new_earned_points)
{
   /* Change the assignment's earned points.                                          */
   p_edit_assignment->earned_points = new_earned_points;
   return;
}

/**************************************************************************************/
/*                               Edit the total points                                */
/**************************************************************************************/
void edit_total_points(assignment *p_edit_assignment, float new_total_points)
{
   /* Change the assignment's total points.                                           */
   p_edit_assignment->total_points = new_total_points;
   return;
}

/**************************************************************************************/
/*                             Delete the assignments                                 */
/**************************************************************************************/
void delete_assignments(assignment *p_edit_assignment, int length)
{
   /* Call Jonathan's remove function without returning the assignment.               */
   if (p_edit_assignment == NULL)
      return;
   memset(p_edit_assignment, 0, length);
}

/**************************************************************************************/
/*                              Filter the assignments                                */
/**************************************************************************************/
assignment *assignment_filter(assignment *p_assignment_array, int array_length, 
                              int is_complete,                int *p_filtered_count)
{
   assignment *p_current_assignment;          /* Pointer to every assignment          */
   assignment *p_filtered_assignment_array;   /* Pointer to filtered assignemtns      */
   assignment *p_current_filtered_assignment; /* Pointer to the filtered assignments  */
   int        *p_filter_array,                /* Pointer to the filtered array        */
              filter_array_length = 0;        /* Length of the filtered array         */
   int        *p_current_filter;              /* Pointer to every item in list        */

   /* Allocate memory for the list of assignments                                     */
   if ((p_filter_array = (int *)malloc((array_length * sizeof(int)))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the assignment filter.");
      printf(    "       Program is aborting.");
      exit  (EXIT_FAILURE);
   }
   
   /* Get the filtered assignments                                                    */
   p_current_filter = p_filter_array;
   for (p_current_assignment = p_assignment_array;
        p_current_assignment - p_assignment_array < array_length;
        p_current_assignment++, p_current_filter++)
   {
      *p_current_filter = p_current_assignment->completed == is_complete;
      if ((p_current_assignment->completed == 0) == (is_complete == 0))
         filter_array_length++;
   }
   
   /* Allocate memory for the list of assignments                                     */
   if ((p_filtered_assignment_array = (assignment *)malloc((filter_array_length * sizeof(assignment)))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the filtered assignments.");
      printf(    "       Program is aborting.");
      exit  (EXIT_FAILURE);
   }
   
   p_current_filtered_assignment = p_filtered_assignment_array;
   
   /* Get the filtered assignments                                                    */
   *p_filtered_count = 0;
   for (p_current_assignment = p_assignment_array, p_current_filter = p_filter_array;
        p_current_assignment - p_assignment_array < array_length;
        p_current_assignment++, p_current_filter++)
   {
      {
      if (*p_current_filter)
      {
         *p_current_filtered_assignment = *p_current_assignment;
         p_current_filtered_assignment++;
         (*p_filtered_count)++;
      }
      }
   }

   free(p_filter_array);

   /* Return filtered assignment list                                                 */
   return p_filtered_assignment_array;
}

/**************************************************************************************/
/*                                  Sort the assignments                              */
/**************************************************************************************/
void sort(assignment       *p_assignment_array, int number_elements, 
          compare_function *p_compars,          int cmplen)
{
   /* Quicksort the array                                                             */
   quicksort(p_assignment_array, p_assignment_array + number_elements - 1, p_compars, cmplen);
}

/**************************************************************************************/
/*                                 Sort the assignments                               */
/**************************************************************************************/
void quicksort(assignment *p_low, assignment *p_high, compare_function *p_compars, 
               int        cmplen)
{
   /* Keep recursing when low bound is less than high bound                           */
   if (p_low < p_high)
   {
      /* Get the pivot                                                                */
      assignment *p_pivot = partition(p_low, p_high, p_compars, cmplen);

      /* Recursively sort to the left and the right of the pivot                      */
      quicksort(p_low, p_pivot - 1, p_compars, cmplen);
      quicksort(p_pivot + 1, p_high, p_compars, cmplen);
   }
}

/**************************************************************************************/
/*                              Partition the assignments                             */
/**************************************************************************************/
assignment *partition(assignment *p_low, assignment *p_high, compare_function *p_compars, 
                      int        cmplen)
{
   assignment *p_left = p_low;
   for (assignment *p_right = p_low; p_right < p_high; p_right++)
      /* Swap elements if value of j compares less than value of high                 */
      if (compare(p_right, p_high, p_compars, cmplen) <= 0)
         swap(p_left++, p_right);

   /* Swap the pivot to its sorted position                                           */
   swap(p_left, p_high);
   return p_left;
}

/**************************************************************************************/
/*                     Swap assigments that are out of order                          */
/**************************************************************************************/
void swap(assignment *p_assignment1, assignment *p_assignment2)
{
   assignment temp; /* Temporary holder for original first value when swapping        */

   temp           = *p_assignment1;
   *p_assignment1 = *p_assignment2;
   *p_assignment2 = temp;
}

/**************************************************************************************/
/*                              Compare two assignments                               */
/**************************************************************************************/
int compare(assignment *p_assignment1, assignment *p_assignment2, compare_function *p_compars, int cmplen)
{
   int result = 0; /* Store compare result                                            */

   /* Loop processing compare functions until non-zero result or functions exhausted  */
   for (compare_function *p_function = p_compars; result == 0 && (*p_function) != NULL && p_function - p_compars < cmplen; p_function++)
      result = (*p_function)(p_assignment1, p_assignment2);
   
   return result;
}
