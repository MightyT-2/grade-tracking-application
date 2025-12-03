#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
//#include <menu.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

#define TGT_GRADE_FILE_NAME "save-files/target-grade.bin"
#define COURSE_FILE_NAME    "save-files/courses.bin"

#define TITLE_COLOR_PAIR  1
#define HEADER_COLOR_PAIR 2
#define GREEN_COLOR_PAIR  3
#define BLUE_COLOR_PAIR   4
#define YELLOW_COLOR_PAIR 5
#define RED_COLOR_PAIR    6

#define RED    "\x1b[31m"
#define GREEN  "\x1b[32m"
#define ORANGE "\x1b[33m"
#define BLUE   "\x1b[34m"
#define COLOR_RESET  "\x1b[0m"

#define PREFERRED_MENU_WIDTH 80
#define PREFERRED_MENU_HEIGHT 25

/******************************************************************************/
/* Helper functions                                                           */
/******************************************************************************/

assignment create_assignment(int id, int month, int day, char *name, float earned_points, float total_points)
{
   assignment assignment;

   assignment.id                    = id;
   assignment.completion_date.month = month;
   assignment.completion_date.day   = day;
   strncpy(assignment.name, name, sizeof(assignment.name));
   assignment.earned_points         = earned_points;
   assignment.total_points          = total_points;

   return assignment;
}

/* Remove leading and trailing spaces from a string. */
/* Returns the pointer passed in. */
char *trim_spaces(char *p_name) {
   char *start = p_name;
   char *end;

   /* Skip leading spaces */
   while (isspace((unsigned char)*start))
   {
      start++;
   }

   /* If all characters are spaces, make it an empty string */
   if (*start == '\0') 
   {
      *p_name = '\0';
   }
   else
   {
      /* Find the end of the string */
      end = start + strlen(start) - 1;
      while (end > start && isspace((unsigned char)*end))
      {
         end--;
      }
   
      /* Create a new null terminator */
      *(end + 1) = '\0';
   
      /* Move nonspaces to the beginning of the string */
      memmove(p_name, start, end - start + 2);
   }

   return p_name;
}

/* Replace spaces with secified character. Returns the passed in string. */
char *replace_spaces(char *str, char sub)
{
   char *c;

   while ((c = strchr(str, ' ')) != NULL)
      *c = sub;

   return str;
}

/******************************************************************************/
/* Input functions                                                            */
/******************************************************************************/
/* Get char user option */
void get_user_option(char *in)
{
   char buffer[10]; /* Input buffer */

   sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", in);
   *in = toupper(*in);
}

/* Get int from user. Returns whether an int was successfully read. */
int get_int(int *in)
{
   char buffer[20]; /* Input buffer */

   return sscanf(fgets(buffer, sizeof(buffer), stdin), "%d", in);
}

/* Get float from user. Returns whether a float was successfully read. */
int get_float(float *in)
{
   char buffer[20]; /* Input buffer */

   return sscanf(fgets(buffer, sizeof(buffer), stdin), "%f", in);
}

/* Get string from user. Returns the passed in string. */
char *get_string(char *in, int max_len)
{
   char buffer[200]; /* Input buffer */

   trim_spaces(fgets(buffer, sizeof(buffer), stdin))[max_len - 1] = '\0';
   return strncpy(in, buffer, max_len - 1);
}

/******************************************************************************/
/* Data retrieval and display                                                 */
/******************************************************************************/

assignment get_assignment()
{
   assignment assignment;  /* Local assignment variable  */
   int        max_day,     /* Max days in selected month */
              input_valid; /* Verify user input */

   /* Prompt the user for the assignment name */
   printf("\nPlease enter the following information:\n");
   printf("    Assignment Name: ");
   get_string(assignment.name, sizeof(assignment.name));

   /* Prompt and receive the completion month number */
   do
   {
      printf("    Month of Completion Date (number, not name): ");
      if ((input_valid = get_int(&assignment.completion_date.month)))
      {
         if (!(input_valid = assignment.completion_date.month > 0 && assignment.completion_date.month <= 12))
            printf("    Invalid month: Expected between 1 and 12.\n");
      }
      else
         printf("    Invalid number.\n");
   }
   while (!input_valid);

   /* Prompt and receive the completion day number */
   max_day = assignment.completion_date.month == 2 ? 29 : strchr("\x04\x06\x09\x0B", assignment.completion_date.month) != NULL ? 30 : 31;
   do
   {
      printf("    Day of Completion Date: ");
      if ((input_valid = get_int(&assignment.completion_date.day)))
      {
         if (!(input_valid = assignment.completion_date.day > 0 && assignment.completion_date.day <= max_day))
            printf("    Invalid day: Expected between 1 and %d.\n", max_day);
      }
      else
         printf("    Invalid number.\n");
   }
   while (!input_valid);

   /* Prompt and receive the assignment value in points */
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

   /* Prompt and receive the points earned on the assignment */
   do
   {
      printf("    Points Earned on the Assignment (negative if uncompleted): ");
      if (!(input_valid = get_float(&assignment.earned_points)))
         printf("    Invalid number.\n");
   }
   while (!input_valid);

   /* Mark whether the assignment was completed */
   assignment.completed = assignment.earned_points >= 0;
   if (!assignment.completed)
      assignment.earned_points = 0.0f;

   /* Return the assignment to the calling function */
   return assignment;
}

void display_assignments(assignment *p_assignments, int number_elements, int reassign_ids)
{
   assignment *p_assignment;  /* Assignment being printed            */
   char       *completed;     /* String indicating completion status */
   char       date_str[10];   /* Date in string form                 */
   char       *current_color; /* Current color based on grade        */
   int        current_id = 1; /* Id for each assignment line         */
   float      current_grade;  /* Percent grade for assignment        */
   
   printf("\n+----+-------+--------------------------------+-------------------------+-----------+");
   printf("\n| ID | Date  | Name                           | Grade                   | Completed |");
   printf("\n+----+-------+--------------------------------+-------------------------+-----------+");

   for (p_assignment = p_assignments; p_assignment - p_assignments < number_elements; p_assignment++)
   {
      /* Assign IDs before displaying */
      if (reassign_ids)
         p_assignment->id = current_id++;

      /* Display yes or no based on completed flag */
      if (p_assignment->completed == true)
         completed = "Yes";
      else
         completed = "No";

      /* Determine color of grade record */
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
      
      /* Create date string */
      snprintf(date_str, sizeof(date_str), "%02d/%02d", p_assignment->completion_date.month, p_assignment->completion_date.day);

      /* Avoid dividing by zero */
      if (p_assignment->total_points <= 0.0f)
         current_grade = 0.0f;
      else 
         current_grade = (p_assignment->earned_points / p_assignment->total_points) * 100.0f;

      /* Print the assignment rows */
      printf("\n| %s%2d%s | %s%5s%s | %s%-30s%s | %s%6.2f/%6.2f (%6.2f%%)%s | %s%-3s%s       |",
       current_color, p_assignment->id,   COLOR_RESET,  /* ID */
       current_color, date_str,           COLOR_RESET,  /* Date */
       current_color, p_assignment->name, COLOR_RESET,  /* Name */
       current_color, p_assignment->earned_points, p_assignment->total_points,
          current_grade, COLOR_RESET,                   /* Score */
       current_color, completed,          COLOR_RESET); /* Completed */
   }

   printf("\n+----+-------+--------------------------------+-------------------------+-----------+\n\n");
}

/******************************************************************************/
/* Menus                                                                      */
/******************************************************************************/
/* Manage grades for a course */
void manage_grades(const char *p_assignments_filename)
{
   char menu_selection; /* Menu option from user */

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
         /* Prompt and receive assignment name and values */
         save_file_assignment(p_assignments_filename, get_assignment());
         printf("\nYay! It saved!");
         printf("\n\n");
         break;

      case 'B':
         /* Edit an existing assignment */
         edit_assignments(p_assignments_filename);
         break;

      case 'C':
         /* List assignments menu */
         list_assignments(p_assignments_filename);
         break;

      case 'D':
         calculate_current_grade(p_assignments_filename, 1);
         break;

      case 'E':
         /* Set the target grade for the course */
         set_target_grade();
         printf("Target grade is now set to %.2f%%\n", get_target_grade());
         break;

      case 'F':
         /* Determine how many points are necessary to achieve the target grade */
         calculate_points_needed(p_assignments_filename);
         break; 

      case 'G':
         break;
         
      default:
         printf("\nInvalid menu option.");
      }
   }
   while (menu_selection != 'G');
}

/* Process filtering, sorting and printing assignments */
void list_assignments(const char *p_assignments_filename)
{
   char             list_selection;               /* The list option from the user */
   compare_function compars[2];                   /* Array of compare functions */
   int              cmplen = 0;                   /* Length of compare function array */
   char             selected[] = {'\0', '\0'};    /* Already selected sort parameters */
   assignment       *p_assignments;               /* Array of assignments */
   assignment       *p_filtered_assignments;      /* Filtered array of assignments */
   int              num_assignments;              /* Assignments in original array */
   int              num_filtered_assignments = 0; /* Assignments in filtered array */
   int              input_valid;

   /* Return if there are no assignments to list */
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
         /* Do not filter assignments */
         p_filtered_assignments = p_assignments;
         num_filtered_assignments = num_assignments;
         break;
      
      case 'B':
         /* Filter assignments by status completed */
         p_filtered_assignments = assignment_filter(p_assignments, num_assignments, 1, &num_filtered_assignments);
         break;

      case 'C':
         /* Filter assingments by status incompleted */
         p_filtered_assignments = assignment_filter(p_assignments, num_assignments, 0, &num_filtered_assignments);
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

      /* Do not sort by the same parameter twice */
      if (strchr(selected, list_selection) != NULL)
      {
         printf("\nYou already selected this parameter.\n");
         continue;
      }
      
      switch (list_selection)
      {
      case 'A':
         /* Compare by name */
         compars[cmplen] = namecmp;
         break;
      
      case 'B':
         /* Compare by date */
         compars[cmplen] = datecmp;
         break;
      
      case 'C':
         /* Compare by grade */
         compars[cmplen] = gradepcmp;
         break;
      
      case 'D':
         /* Compare by point value */
         compars[cmplen] = pointvaluecmp;
         break;
      
      default:
         printf("\nInvalid menu option.\n");
         continue;
      }

      selected[cmplen++] = list_selection;
      
      if (cmplen >= 2)
         break;
      
      /* Prompt user to to sort for a second parameter */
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

   /* Sort the array and display the assignments */
   sort(p_filtered_assignments, num_filtered_assignments, compars, cmplen);
   display_assignments(p_filtered_assignments, num_filtered_assignments, true);

   free(p_filtered_assignments);
}

/* Edit an assignment */
void edit_assignments(const char *p_assignments_filename)
{
   char       menu_choice;
   char       delete = 'N';
   char       repeat = 'A';
   char       new_name[31];
   char       completion_status;
   float      new_earned_points;
   float      new_total_points;
   date       new_completion_date;        
   assignment editing_assignment;
   assignment *assignment_array;
   int        array_length;
   int        id;
   int        input_valid;
   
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
   
      /* Loop the assignment editing menu */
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
               delete_assignment(p_assignments_filename, editing_assignment.name);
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
            int max_day = new_completion_date.month == 2 ? 29 : strchr("\x04\x06\x09\x0B", new_completion_date.month) != NULL ? 30 : 31;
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
            /* editing_assignment = Jonathan's getter function */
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
            /* editing_assignment = Jonathan's getter function */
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
                  delete_assignment(p_assignments_filename, editing_assignment.name);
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
         if (strchr("AGH", menu_choice) == NULL) /* Renaming and deleting manage saving differently */
         {
            delete_assignment(p_assignments_filename, editing_assignment.name);
            save_file_assignment(p_assignments_filename, editing_assignment);
         }
   
         if (menu_choice != 'H' && delete != 'Y')
         {
            if (menu_choice != 'F') /* Don't redisplay assignment after it was displayed */
            {
               /* Display the edited assignment for the user to see changes */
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

/******************************************************************************/
/* Assignment file management functions                                       */
/******************************************************************************/
/* Save a new assignment to the file. Returns whether the save was successful.*/
int save_file_assignment(const char *p_assignments_filename,
                         assignment new_assignment)
{
   FILE *asgmt_file;  /* Points to assignments save file                      */
   int  save_success; /* Tells if the data was successfully added to the file */
   
   /* Open the assignments save file in append mode */
   asgmt_file = fopen(p_assignments_filename, "ab");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: Error writing to %s. Program aborting.", p_assignments_filename);
      exit  (EXIT_FAILURE);
   }

   /* Add the new assignment                                                  */
   save_success = fwrite(&new_assignment, sizeof(assignment), 1, asgmt_file);

   /* Close the file and return the success flag                              */
   fclose(asgmt_file);
   return save_success == 1;
}

/* Get the number of assignments being stored in the file                     */
int count_assignments(const char *p_assignments_filename)
{
   FILE *asgmt_file;        /* Points to assignments save file                */
   long file_size;          /* Length of the save file                        */
   int  number_assignments; /* Number of assignments in the file              */

   /* Open the assignments save file in read mode */
   if ((asgmt_file = fopen(p_assignments_filename, "rb")) == NULL)
      return 0;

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
assignment *get_file_assignments(const char *p_assignments_filename)
{
   FILE       *asgmt_file;        /* Points to assignments save file          */
   int        number_assignments; /* Number of assignments in the file        */
   assignment *p_assignments;     /* Points to the list of assignments        */

   number_assignments = count_assignments(p_assignments_filename);

   if (number_assignments == 0)
   {
      return NULL;
   }

   /* Allocate memory for the list of assignments                             */
   if ((p_assignments = (assignment*)malloc(number_assignments * sizeof(assignment))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the assignment list.");
      printf(  "         Program is aborting.");
      exit  (EXIT_FAILURE);
   }

   /* Load the data from the file into the assignments list                   */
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

/* Delete an assignment of a given name from the file. Returns whether the    */
/* deletion was successful.                                                   */
int delete_assignment(const char *p_assignments_filename, const char *p_assignment_name)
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
   asgmt_file      = fopen(p_assignments_filename, "rb");
   if (asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", p_assignments_filename);
      exit  (EXIT_FAILURE);
   }
   temp_asgmt_file = fopen(temp_file_name, "wb");
   if (temp_asgmt_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", temp_file_name);
      exit  (EXIT_FAILURE);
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
   if (remove(p_assignments_filename) != 0)
   {
      printf("\n\nERROR: Unable to delete %s file", p_assignments_filename);
   }

   /* Rename the temporary file */
   if (rename(temp_file_name, p_assignments_filename))
   {
      printf("\n\nERROR: Unable to rename file %s.", temp_file_name);
      printf(  "\n       Program aborting.");
   }

   return delete_success;
   
}

/******************************************************************************/
/* Course file management function                                            */
/******************************************************************************/
/* Count the courses in the save file                                         */
int count_courses()
{
   FILE *p_course_file;   /* Points to the courses save file                  */
   long course_file_size; /* Length of the courses save file                  */
   int  number_courses;   /* Number of courses in the save file               */

   /* Open the courses file in read mode                                      */
   if ((p_course_file = fopen(COURSE_FILE_NAME, "rb")) == NULL)
   {
      return 0;
   }

   /* Count the number of courses                                             */
   fseek(p_course_file, 0, SEEK_END);
   course_file_size = ftell(p_course_file);

   /* Close the file and return the number of courses                         */
   fclose(p_course_file);
   if (sizeof(course) == 0)
   {
      number_courses = 0;
   }
   else
   {
      number_courses = (int)course_file_size / sizeof(course);
   }
   return number_courses;
}

/* Get the list of courses from the file                                      */
course *get_courses()
{
   FILE   *p_course_file; /* Points to the course save file                   */
   course *p_courses;     /* Points to the course list                        */
   int    number_courses = count_courses();
                          /* Number of courses in the file                    */

   if (number_courses == 0)
   {
      return NULL;
   }

   /* Allocate memory for the list of courses                                 */
   if ((p_courses = (course *)malloc(number_courses * sizeof(course))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_courses().");
      printf(  "\n       Unable to allocate memory for the course list.");
      printf(  "         Program is aborting.");
      exit  (EXIT_FAILURE);
   }

   /* Load the course data from the file into the list                        */
   p_course_file = fopen(COURSE_FILE_NAME, "rb");
   if (p_course_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.",
                                                              COURSE_FILE_NAME);
      exit  (EXIT_FAILURE);
   }
   fread (p_courses, sizeof(course), number_courses, p_course_file);
   fclose(p_course_file);
   return p_courses;
}

/* Save a list of courses to the file, overwriting what was there before      */
void save_courses(course *p_course_list, int number_courses)
{
   FILE   *p_course_file; /* Points to the course save file                   */
   course *p_course; /* Points to every course in the list                    */

   /* Open the courses file in write mode                                     */
   p_course_file = fopen(COURSE_FILE_NAME, "wb");
   if (p_course_file == NULL)
   {
      printf("\n\nERROR: File \"%s\" not found. Program aborting.", 
                                                              COURSE_FILE_NAME);
      exit  (EXIT_FAILURE);
   }

   /* Save every assignment in the list to the file                           */
   for (p_course = p_course_list; (p_course - p_course_list) < number_courses; 
                                                                     p_course++)
   {
      fwrite(p_course, sizeof(course), 1, p_course_file);
   }

   /* Close the file and return                                               */
   fclose(p_course_file);
   return;
}

/* Get a pointer to the course with a given id in a list with the given id    */
course *get_course_by_id(course *p_course_list, int num_courses, int target_id)
{
   course *p_course; /* Points to each course in the course list              */

   for (p_course = p_course_list; (p_course - p_course_list) < num_courses; 
                                                                     p_course++)
   {
      if (p_course->id == target_id)
      {
         return p_course;
      }
   }
   return NULL;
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
   int   input_valid;

   printf("\n\n");
   do
   {
      printf("Enter your target course grade percentage: ");
      if ((input_valid = get_float(&target_grade)))
      {
         if (!(input_valid = target_grade >= 0.0f))
            printf("Target grade percentage must be non-negative.");
      }
      else
         printf("Invalid number.");
   }
   while (!input_valid);
   if ((tgt_grade_file = fopen(TGT_GRADE_FILE_NAME, "wb")) == NULL)
   {
      printf("\n\nERROR: Error writing to %s. Program aborting.", TGT_GRADE_FILE_NAME);
      exit  (EXIT_FAILURE);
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
void calculate_points_needed(const char *p_assignments_filename)
{
   int   input_valid;
   char  menu_selection;    /* Any of the user's menu selections              */
   int   asgmt_id;          /* ID of the assignment in question               */
   float asgmt_point_value; /* Number of points the assigment is worth        */
   float points_remaining;  /* Number of points remaining in the course       */
   float points_needed;     /* Number of points needed for the target grade   */
   float current_total;     /* Number of points achieved in the course so far */
   float current_possible;  /* Number of possible points in the course so far */

   assignment target_assignment;
   assignment *p_assignments = get_file_assignments(p_assignments_filename); 
                            /* Points to the list of assignments              */
   int        number_asgmts  = count_assignments(p_assignments_filename);
                            /* Number of saved assignments                    */
   float      target_grade   = get_target_grade() / 100.0f;
                            /* Student's grade goal as a decimal              */

   /* Calculate the number of points possible and points achieved so far      */
   current_total    = get_all_points_received(p_assignments, number_asgmts);
   current_possible = get_all_points_possible(p_assignments, number_asgmts);

   while (true)
   {
      printf("\n\nWhich points would you like to calculate for the target grade?");
      printf("\n\n  A - Points needed for one assignment");
      printf(  "\n  B - Points needed for the rest of the course.");
      printf("\n\n >> ");
      get_user_option(&menu_selection);
      
      switch (menu_selection)
      {
      case 'A':
         /* Calculate the points needed for one assignment                       */
         /* Loop until the user gives a valid answer                             */
         do
         {
            printf("\nHave you already saved the assignment? (Y/N): ");
            get_user_option(&menu_selection);
            switch (menu_selection)
            {
            case 'Y':
               /* Check that there are existing assignments                      */
               if (number_asgmts > 0)
               {
                  display_assignments(p_assignments, number_asgmts, true);
                  /* Loop until the user gives a valid ID number                 */
                  do
                  {
                     printf("Enter the ID of the assignment you wish to use: ");
                     if ((input_valid = get_int(&asgmt_id)))
                     {
                        target_assignment = get_assignment_by_id(asgmt_id, p_assignments, 
                                                                     number_asgmts);
                        if ((input_valid = target_assignment.id > 0))
                           asgmt_point_value = target_assignment.total_points;
                        else
                           printf("There is no assignment with the id %d.\n", asgmt_id);
                     }
                     else
                        printf("Invalid number.\n");
                  }
                  while (!input_valid);
               }
               /* If there are no existing assignments, say so                   */
               else
               {
                  printf("There are no existing assignments.");
               }
               asgmt_point_value = target_assignment.total_points;
               break;
            
            case 'N':
               /* Use an unsaved assignment                                      */
               do
               {
                  printf("Enter the number of points the assignment is worth: ");
                  if ((input_valid = get_float(&asgmt_point_value)))
                  {
                     if (!(input_valid = asgmt_point_value > 0))
                        printf("Assignment points must be greater than 0.\n");
                  }
                  else
                     printf("Invalid number.\n");
               }
               while (!input_valid);
               break;
            
            default:
               printf("Invalid: Please enter either \"Y\" or \"N\".");
            }
         }
         while (strchr("YN", menu_selection) == NULL);
   
         /* Calculate and print the number of points needed for this             */
         /* assignment to achieve the target grade                               */
         points_needed = (target_grade * (current_possible + asgmt_point_value))
                                                                  - current_total;
         printf("\nIn order to maintain your target grade of %.2f, you will need", 
                                                            get_target_grade());
         printf("\nto get %.2f points (%.2f%%) on this assignment.", 
                     points_needed, (points_needed / asgmt_point_value) * 100.0f);
         break;
      
      case 'B':
         /* Calculate the points needed for all remaining assignments            */
         do
         {
            printf("\nHave you already entered all uncompleted assignments? (Y/N): ");
            get_user_option(&menu_selection);
            switch (menu_selection)
            {
            case 'Y':
               /* Use all existing uncompleted assignments                       */
               points_remaining = calculate_uncompleted_points(p_assignments, 
                                                               number_asgmts);
               break;
            
            case 'N':
               /* Manually input the remaining point in the course                */
               do
               {
                  printf("Enter the number of points remaining in the course: ");
                  if ((input_valid = get_float(&points_remaining)))
                  {
                     if (!(input_valid = points_remaining > 0))
                        printf("Remaining points must be greater than 0.\n");
                  }
                  else
                     printf("Invalid number.\n");
               }
               while (!input_valid);
               break;
            
            default:
               printf("Invalid: Please enter either \"Y\" or \"N\".");
            }
         }
         while (strchr("YN", menu_selection) == NULL);
   
         /* Calculate and return the number of points needed for the rest of     */
         /* the semester to achieve the target grade                             */
         points_needed = (target_grade * (current_possible + points_remaining))
                                                                  - current_total;
         printf("\nIn order to maintain your target grade of %.2f, you will need", 
                                                            get_target_grade());
         printf("\nto get %.2f points (%.2f%%) over all remaining assignments.",
                     points_needed, (points_needed / points_remaining) * 100.0f);
         break;
      
      default:
         printf("\nInvalid menu option.");
         continue; /* Continue looping on invalid menu option */
      }
      break; /* Exit loop on valid menu option */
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

/* Get the total number of points received so far in the course               */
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

/* Get the total number of points available in the course so far              */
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
      if (!p_assignments[asgmt_index].completed)
      {
         uncompleted_points += p_assignments[asgmt_index].total_points;
      }
   }
   return uncompleted_points;
}

/******************************************************************************/
/* Assignment editing functions                                               */
/******************************************************************************/

void edit_name(assignment *p_edit_assignment, const char *new_name)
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

void delete_assignments(assignment *p_edit_assignment, int length)
{
   /* Call Jonathan's remove function without returning the assignment. */
   if (p_edit_assignment == NULL)
      return;
   memset(p_edit_assignment, 0, length);
}

/******************************************************************************/
/* Data manipulation functions                                                */
/******************************************************************************/

/********************************* Filter *************************************/

assignment *assignment_filter(assignment *p_assignment_array, int array_length, int is_complete, int *p_filtered_count)
{
   assignment *p_current_assignment;
   assignment *p_filtered_assignment_array;
   assignment *p_current_filtered_assignment;
   int        *p_filter_array;
   int        *p_current_filter;

   /* Allocate memory for the list of assignments */
   if ((p_filter_array = (int *)malloc((array_length * sizeof(int)))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the assignment filter.");
      printf(  "         Program is aborting.");
      exit  (EXIT_FAILURE);
   }
   
   /* Get the filtered assignments */
   p_current_filter = p_filter_array;
   for (p_current_assignment = p_assignment_array;
        p_current_assignment - p_assignment_array < array_length;
        p_current_assignment++, p_current_filter++)
   {
      *p_current_filter = p_current_assignment->completed == is_complete;
      if ((p_current_assignment->completed == 0) == (is_complete == 0))
         (*p_filtered_count)++;
   }
   
   /* Allocate memory for the list of assignments */
   if ((p_filtered_assignment_array = (assignment *)malloc(((*p_filtered_count) * sizeof(assignment)))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_file_assignments().");
      printf(  "\n       Unable to allocate memory for the filtered assignments.");
      printf(  "         Program is aborting.");
      exit  (EXIT_FAILURE);
   }
   
   p_current_filtered_assignment = p_filtered_assignment_array;
   
   /* Get the filtered assignments */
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

   /* Return filtered assignment list */
   return p_filtered_assignment_array;
}

/********************************** Sort **************************************/

void       quicksort (      assignment *p_low,         assignment *p_high,
                      compare_function *p_compars,            int cmplen);
   /* Recursive quicksort algorithm function */
assignment *partition(      assignment *p_low,         assignment *p_high,
                      compare_function *p_compars,            int cmplen);
   /* Partition array for recursion */
void       swap      (      assignment *p_assignment1, assignment *p_assignment2);
   /* Swap two assignments */
int        compare   (      assignment *p_assignment1, assignment *p_assignment2,
                      compare_function *p_compars,            int cmplen);
   /* Compare two assignments */

void sort(assignment *p_assignment_array, int number_elements, compare_function *p_compars, int cmplen)
{
   /* Quicksort the array */
   quicksort(p_assignment_array, p_assignment_array + number_elements - 1, p_compars, cmplen);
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
   assignment temp; /* Temporary holder for original first value when swapping */

   temp           = *p_assignment1;
   *p_assignment1 = *p_assignment2;
   *p_assignment2 = temp;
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
/* Comparison functions                                                       */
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

int coursenamecmp(const void *course1, const void *course2)
{
   return strcmp(((course*)course1)->course_name, ((course*)course2)->course_name);
}

/******************************************************************************/
/* Calculate current grade                                                    */
/******************************************************************************/

float calculate_current_grade(const char *p_assignments_filename, int print_output)
{
   int        number_assignments;
   assignment *assignment_array;
   float      total_earned = 0.0f;
   float      total_possible = 0.0f;
   float      percentage;

   number_assignments = count_assignments(p_assignments_filename);

   if (number_assignments == 0)
   {
      if (print_output)
      {
         printf("\nNo assignments found. Please add assignments first.\n");
      }
      return 0;
   }

   assignment_array = get_file_assignments(p_assignments_filename);
   if (assignment_array == NULL)
   {
      if (print_output)
      {
         printf("\nAn Error has occured.\n");
      }
      return 0;
   }

   /* Sum all earned and total points */
   for (int i = 0; i < number_assignments; i++)
   {
      total_earned  += assignment_array[i].earned_points;
      total_possible += assignment_array[i].total_points;
   }
   
   total_possible -= calculate_uncompleted_points(assignment_array, number_assignments);

   if (total_possible <= 0.0f)
   {
      if (print_output)
      {
         printf("\nERROR: Total possible points are zero. Cannot calculate grade.\n");
      }
      free(assignment_array);
      return 0;
   }

   /* Calculate percentage */
   percentage = (total_earned / total_possible) * 100.0f;

   if (print_output)
   {
      /* Display results */
      printf("\n Total Earned Points : %.2f", total_earned);
      printf("\n Total Possible Points : %.2f", total_possible);
      printf("\n Current Grade : %.2f \n\n", percentage);
   }
   

   free(assignment_array);

   return percentage;
}

/******************************************************************************/
/* Courses                                                                    */
/******************************************************************************/

void create_course()
{
   course new_course,
          *p_courses;
   char   confirm_save;
   int    course_count,
          input_valid;

   printf("\n\nPlease enter the following information:");

   printf("\n  Course Name: ");
   get_string(new_course.course_name, sizeof(new_course.course_name));

   printf("  Instructor: ");
   get_string(new_course.instructor, sizeof(new_course.instructor));

   printf("  Course Number: ");
   get_string(new_course.course_number, sizeof(new_course.course_number));

   /* Assign file name */
   sprintf(new_course.file_name, "save-files/%s-assignments.bin", new_course.course_name);
   replace_spaces(new_course.file_name, '_');

   /* Get save or discard choice */
   do
   {
      printf("\nDo you want to save this course to your courses list? (Y/N): ");
      get_user_option(&confirm_save);

      if (!(input_valid = strchr("YN", confirm_save) != NULL))
         printf("Invalid: Please enter either \"Y\" or \"N\".");
   }
   while (!input_valid);

   /* Save or discard depending on user selection */
   if (confirm_save == 'Y')
   {
      p_courses    = get_courses();
      course_count = count_courses();
      p_courses    = realloc(p_courses, (course_count + 1) * sizeof(course));

      p_courses[course_count] = new_course;
      course_count++;

      save_courses(p_courses, course_count);

      printf("\nCourse saved!");
   }
   else
   {
      printf("\nNew course has been discarded.");
   }
}

void display_courses(course *p_courses, int number_of_elements, int reassign_ids)
{
   int    current_id = 1;
   course *p_current_course;
   char   *current_color;
   float  course_grade;
   
   qsort(p_courses, number_of_elements, sizeof(course), coursenamecmp);

   if(number_of_elements > 0)
   {
      printf("\n+----+--------------------------------+----------------------+------------+--------+");
      printf("\n| ID | Name                           | Instructor           | Number     | Grade  |");
      printf("\n+----+--------------------------------+----------------------+------------+--------+");

      for (p_current_course = p_courses; p_current_course - p_courses < number_of_elements; p_current_course++)
      {
         course_grade = calculate_current_grade(p_current_course->file_name, 0);

         /* Determine color of grade record */
         if (course_grade >= 90.0f) /* A */
            current_color = GREEN;
         else
         if (course_grade >= 80.0f) /* B */
            current_color = BLUE;
         else
         if (course_grade >= 70.0f) /* C */
            current_color = COLOR_RESET;
         else
         if (course_grade >= 60.0f) /* D */
            current_color = ORANGE;
         else
            current_color = RED;

         /* Assign IDs */
         if (reassign_ids)
            p_current_course->id = current_id++;

         /* Print */
         printf("\n| %2d | %-30s | %-20s | %-10s | %s%-5.2f%%%s |",
            p_current_course->id,
            p_current_course->course_name,
            p_current_course->instructor,
            p_current_course->course_number,
            current_color, course_grade, COLOR_RESET
         );
      }

      printf("\n+----+--------------------------------+----------------------+------------+--------+");
   }
   else
   {
      printf("\nThere are no courses to display.");
   }
}

/* Make any changes to the courses                                            */
void edit_courses(int id)
{
   char   continue_str,
          new_course_name[31],
          new_course_number[11],
          new_instructor[21],
          user_choice;    
   course *p_courses,
          *p_editing_course;
   int    number_courses,
          input_valid;
   
   p_courses  = get_courses();
   number_courses = count_courses();

   display_courses(p_courses, number_courses, true);
   if (number_courses != 0)
   {
      /* do
      {
         printf("\nEnter the id of the course you want to edit (Enter 0 to cancel): ");
         if ((input_valid = get_int(&id)))
         {
            if (!(input_valid = id >= 0 && id <= number_courses))
               printf("Invalid id");
         }
         else
            printf("Invalid number");
      }
      while (!input_valid); */
      
      if (id != 0)
      {
         p_editing_course = get_course_by_id(p_courses, number_courses, id);

         /* Loop editing courses until stop editing is selected */
         do
         {
            display_courses(p_editing_course, 1, false);
      
            printf(  "\nHow would you like to edit the course?");
            printf("\n\n  A - Change the Course Name");
            printf(  "\n  B - Change Instructor");
            printf(  "\n  C - Change Course Number");
            printf(  "\n  D - Delete Course");
            printf(  "\n  E - Stop Editing");
            printf("\n\n >> ");
            get_user_option(&user_choice);
            printf("\n");
            switch (user_choice)
            {
            case 'A':
               printf("Enter the new course name (Enter \"cancel\" to cancel): ");
               get_string(new_course_name, sizeof(new_course_name));
               if (strcmp(new_course_name, "cancel") != 0)
               {
                  strcpy(p_editing_course->course_name, new_course_name);
                  printf("\nSuccess! The name was changed.");
               }
               break;

            case 'B':
               printf("Enter the new instructor name (Enter \"cancel\" to cancel): ");
               get_string(new_instructor, sizeof(new_instructor));
               if (strcmp(new_instructor, "cancel") != 0)
               {
                  strcpy(p_editing_course->instructor, new_instructor);
                  printf("\nSuccess! The instructor was changed.");
               }
               break;

            case 'C':
               printf("Enter the new course number name (Enter \"cancel\" to cancel): ");
               get_string(new_course_number, sizeof(new_course_number));
               if (strcmp(new_course_number, "cancel") != 0)
               {
                  strcpy(p_editing_course->course_number, new_course_number);
                  printf("\nSuccess! The course number was changed.");
               }
               break;

            case 'D':
               do
               {
                  printf("Are you sure you want to delete the course? (Y/N): ");
                  get_user_option(&user_choice);
                  switch (user_choice)
                  {
                  case 'Y':
                     delete_course(p_courses, &number_courses, id);
                     printf("\ncourse deleted successfully.\n");
                     save_courses(p_courses, number_courses);
                     free(p_courses);
                     return;

                  case 'N':
                     printf("\nDeletion canceled\n");
                     break;
                     
                  default:
                     printf("Invalid: Please enter either \"Y\" or \"N\".");
                  }
               }
               while (strchr("YN", user_choice) == NULL);
               break;

            case 'E':
               break;
               
            default:
               printf("\nInvalid menu option.\n");
            }
            
            if (user_choice != 'E')
            {
               display_courses(p_editing_course, 1, false);
      
               do
               {
                  printf(  "\nDo you want to continue editing or return to manage courses?");
                  printf("\n\n  A - Continue editing");
                  printf(  "\n  B - Return to manage courses");
                  printf("\n\n >> ");
                  get_user_option(&continue_str);
                  if (strchr("AB", continue_str) == NULL)
                     printf("\nInvalid menu option.\n");
               }
               while (strchr("AB", continue_str) == NULL);
            }
         }
         while (continue_str == 'A' && user_choice != 'E');
      }
      
      save_courses(p_courses, number_courses);
      free(p_courses);
   }

   return;
}

/* Delete a course from a course array */
void delete_course(course *p_course_list, int *p_number_courses, int target_id)
{
   course *p_course;        /* Points to every course in the list */
   course *p_course_target; /* Points to the course to be deleted */

   p_course_target = get_course_by_id(p_course_list, *p_number_courses, target_id);

   for (p_course = p_course_target; (p_course - p_course_list) < *p_number_courses - 1; p_course++)
   {
      *p_course = *(p_course + 1);
   }

   (*p_number_courses)--;
}

int create_course_menu ()
{
    // --- Layout Constants (Replaces hardcoded numbers) ---
    const int TOP_BORDER_ROW = 0;             // Row for the top border
    const int TITLE_ROW = 2;                  // Row for the title
    const int TITLE_LEFT_PADDING = 32;         // Column for the title
    const int MENU_SEPARATOR_ROW = 4;         // Row for the separator line below the title
    const int MENU_START_ROW = MENU_SEPARATOR_ROW + 2; // Row where the first menu item starts (5)
    const int MENU_HEADERS_START = MENU_SEPARATOR_ROW + 1;
    const int MENU_LEFT_PADDING = 2;          // Column for the menu items
    const int FOOTER_TEXT_ROW_OFFSET = 1;     // Offset from height to print footer text
    const int BOTTOM_BORDER_ROW_OFFSET = 3;   // Offset from height for the bottom border (height - 3)
    const int LINE_VERTICAL_OFFSET = 2;       // Height reduction for vertical lines (height - 2)
    const int LINE_HORIZONTAL_OFFSET = 2;     // Width reduction for horizontal lines (width - 2)
    // ----------------------------------------------------
                                        
    WINDOW *box_window;
    int choice = 0;
    int highlight = 0;
    int current_option;
    int continue_picking = 1;
    int width;
    int height;
    int top_option_index = 0;
    int max_visible_options;
    int option_index;
    int    options_count  = count_courses();
    int    row;
    course *p_courses       = get_courses();
    char   **menu_options = courses_to_strings(p_courses, options_count);

    if (COLS > PREFERRED_MENU_WIDTH && LINES > PREFERRED_MENU_HEIGHT)
    {
       height = PREFERRED_MENU_HEIGHT;
       width  = PREFERRED_MENU_WIDTH;
    }
    else
    {
       height = LINES;
       width  = COLS;
    }   

    // Calculate the maximum number of options that can fit in the menu area
    max_visible_options = height - MENU_START_ROW - BOTTOM_BORDER_ROW_OFFSET;

    box_window = newwin(height, width, 0, 0);
    keypad(box_window, TRUE);
    init_pair(TITLE_COLOR_PAIR, COLOR_YELLOW, COLOR_BLACK);
    init_pair(HEADER_COLOR_PAIR, COLOR_BLUE, COLOR_BLACK);

    do
    {
       werase(box_window);
       
       /* Horizontal Lines (and the box itself) */
       mvwhline (box_window, TOP_BORDER_ROW,                    0,                  ACS_HLINE, width);
       wattron  (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
       mvwprintw(box_window, TITLE_ROW,                         TITLE_LEFT_PADDING, "%s",      "MANAGE COURSES");
       wattroff (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
       mvwhline (box_window, MENU_SEPARATOR_ROW,                1,                  ACS_HLINE, width - MENU_LEFT_PADDING);
       mvwhline (box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,                  ACS_HLINE, width);

       /* Vertical Lines */
       mvwvline (box_window, TOP_BORDER_ROW, 0,         ACS_VLINE, height - LINE_VERTICAL_OFFSET);
       mvwvline (box_window, TOP_BORDER_ROW, width - 1, ACS_VLINE, height - LINE_VERTICAL_OFFSET);

       /* Corners */
       mvwaddch(box_window, TOP_BORDER_ROW,                    0,         ACS_ULCORNER);
       mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,         ACS_LLCORNER);
       mvwaddch(box_window, TOP_BORDER_ROW,                    width - 1, ACS_URCORNER);
       mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, width - 1, ACS_LRCORNER);

       wattron  (box_window, COLOR_PAIR(HEADER_COLOR_PAIR));
       mvwprintw(box_window, MENU_HEADERS_START, MENU_LEFT_PADDING, "NAME                           NUMBER     INSTRUCTOR             GRADE"); 
       wattroff (box_window, COLOR_PAIR(HEADER_COLOR_PAIR));

       mvwprintw(box_window, height - FOOTER_TEXT_ROW_OFFSET, MENU_LEFT_PADDING, "New: N    Edit: E    Manage: Enter    Delete: D    Quit: Q");


       for (current_option = 0; 
            current_option < max_visible_options && (top_option_index + current_option) < options_count; 
            current_option++)
       {
           option_index = top_option_index + current_option;
           
           row = MENU_START_ROW + current_option; 
           
           /* Highlight the currently selected option */
           if (option_index == highlight)
           {
             wattron  (box_window, A_REVERSE);
             mvwprintw(box_window, row, MENU_LEFT_PADDING, menu_options[option_index]);
             wattroff (box_window, A_REVERSE);
           }
           else
           {
             mvwprintw(box_window, row, MENU_LEFT_PADDING, menu_options[option_index]);
           }
       }
       
       wrefresh(box_window); 
       choice = wgetch(box_window);

       switch(toupper(choice))
       {
          case '\n':
            create_assignment_menu(&p_courses[highlight]);
            break;
          case KEY_UP:
             if (highlight > 0)
             {
                highlight--;
                if (highlight < top_option_index) {
                   top_option_index--;
                }
             }
             break;
          case KEY_DOWN:
             if (highlight < options_count - 1)
             {
                highlight++;
                if (highlight >= top_option_index + max_visible_options) {
                   top_option_index++;
                }
             }
             break;
          case 'N':
             m_create_course(); //$
             break;
          case 'E':
             m_edit_course(highlight); //$
             break;
          case 'D':
             free_strings(menu_options, options_count);
             delete_course(p_courses, &options_count, highlight);
             save_courses(p_courses, options_count);
             menu_options = courses_to_strings(p_courses, options_count);
             break;
          case 'Q':
             continue_picking = 0;
             break; 
          default:
             choice = 0;
             break;
       }
    } while (continue_picking);

    delwin(box_window);
    curs_set(1);
    return choice;
}

int create_assignment_menu (course *p_course)
{
    // --- Layout Constants (Replaces hardcoded numbers) ---
    const int TOP_BORDER_ROW = 0;             // Row for the top border
    const int TITLE_ROW = 2;                  // Row for the title
    const int TITLE_LEFT_PADDING = 32;         // Column for the title
    const int MENU_SEPARATOR_ROW = 4;         // Row for the separator line below the title
    const int MENU_START_ROW = MENU_SEPARATOR_ROW + 2; // Row where the first menu item starts (5)
    const int MENU_HEADERS_START = MENU_SEPARATOR_ROW + 1;
    const int MENU_LEFT_PADDING = 2;          // Column for the menu items
    const int FOOTER_TEXT_ROW_OFFSET = 1;     // Offset from height to print footer text
    const int BOTTOM_BORDER_ROW_OFFSET = 3;   // Offset from height for the bottom border (height - 3)
    const int LINE_VERTICAL_OFFSET = 2;       // Height reduction for vertical lines (height - 2)
    const int LINE_HORIZONTAL_OFFSET = 2;     // Width reduction for horizontal lines (width - 2)
    // ----------------------------------------------------
                                        
    WINDOW *box_window;
    int choice = 0;
    int highlight = 0;
    int current_option;
    int continue_picking = 1;
    int width;
    int height;
    int top_option_index = 0;
    int max_visible_options;
    int option_index;
    int    options_count  = count_assignments(p_course->file_name);
    int    row;
    assignment *p_assignments = get_file_assignments(p_course->file_name);
    getch();
    char   **menu_options     = assignments_to_strings(p_assignments, options_count, p_course->file_name);
    float grade;

    if (COLS > PREFERRED_MENU_WIDTH && LINES > PREFERRED_MENU_HEIGHT)
    {
       height = PREFERRED_MENU_HEIGHT;
       width  = PREFERRED_MENU_WIDTH;
    }
    else
    {
       height = LINES;
       width  = COLS;
    }   

    // Calculate the maximum number of options that can fit in the menu area
    max_visible_options = height - MENU_START_ROW - BOTTOM_BORDER_ROW_OFFSET;

    box_window = newwin(height, width, 0, 0);
    keypad(box_window, TRUE);
    init_pair(TITLE_COLOR_PAIR, COLOR_YELLOW,  COLOR_BLACK);
    init_pair(HEADER_COLOR_PAIR, COLOR_BLUE,   COLOR_BLACK);
    //$
    init_pair(GREEN_COLOR_PAIR,  COLOR_GREEN,  COLOR_BLACK);
    init_pair(BLUE_COLOR_PAIR,   COLOR_BLUE,   COLOR_BLACK);
    init_pair(YELLOW_COLOR_PAIR, COLOR_YELLOW, COLOR_BLACK);
    init_pair(RED_COLOR_PAIR,     COLOR_RED,   COLOR_BLACK);
    //$


    do
    {
       werase(box_window);
       
       /* Horizontal Lines (and the box itself) */
       mvwhline (box_window, TOP_BORDER_ROW,                    0,                  ACS_HLINE, width);
       wattron  (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
       mvwprintw(box_window, TITLE_ROW,                         TITLE_LEFT_PADDING, "%s",      "MANAGE ASSIGNMENTS");
       wattroff (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
       mvwhline (box_window, MENU_SEPARATOR_ROW,                1,                  ACS_HLINE, width - MENU_LEFT_PADDING);
       mvwhline (box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,                  ACS_HLINE, width);

       /* Vertical Lines */
       mvwvline (box_window, TOP_BORDER_ROW, 0,         ACS_VLINE, height - LINE_VERTICAL_OFFSET);
       mvwvline (box_window, TOP_BORDER_ROW, width - 1, ACS_VLINE, height - LINE_VERTICAL_OFFSET);

       /* Corners */
       mvwaddch(box_window, TOP_BORDER_ROW,                    0,         ACS_ULCORNER);
       mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,         ACS_LLCORNER);
       mvwaddch(box_window, TOP_BORDER_ROW,                    width - 1, ACS_URCORNER);
       mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, width - 1, ACS_LRCORNER);

       wattron  (box_window, COLOR_PAIR(HEADER_COLOR_PAIR));
       mvwprintw(box_window, MENU_HEADERS_START, MENU_LEFT_PADDING, "DATE  NAME                             GRADE                 COMPLETED"); //Date  | Name                           | Grade                   | Completed
       wattroff (box_window, COLOR_PAIR(HEADER_COLOR_PAIR));

       mvwprintw(box_window, height - FOOTER_TEXT_ROW_OFFSET, MENU_LEFT_PADDING, "New: N    Edit: ENTER    Delete: D    Quit: Q");


       for (current_option = 0; 
            current_option < max_visible_options && (top_option_index + current_option) < options_count; 
            current_option++)
       {
            option_index = top_option_index + current_option;
           
            row = MENU_START_ROW + current_option; 

            /* Set the color of the string based on an assignment grade       */
            grade = p_assignments[option_index].earned_points / p_assignments[option_index].total_points;
            if ((grade * 100.0f) >= 90.0f) /* A */
               wattron(box_window, COLOR_PAIR(GREEN_COLOR_PAIR)); //$
            else
            if ((grade * 100.0f) >= 80.0f) /* B */
               wattron(box_window, COLOR_PAIR(BLUE_COLOR_PAIR));
            else
            if ((grade * 100.0f) >= 70.0f); /* C */
            else
            if ((grade * 100.0f) >= 60.0f) /* D */
               wattron(box_window, COLOR_PAIR(YELLOW_COLOR_PAIR));
            else
               wattron(box_window, COLOR_PAIR(RED_COLOR_PAIR));
               
           /* Highlight the currently selected option */
           if (option_index == highlight)
           {
             wattron  (box_window, A_REVERSE);
             mvwprintw(box_window, row, MENU_LEFT_PADDING, menu_options[option_index]);
             wattroff (box_window, A_REVERSE);
           }
           else
           {
             mvwprintw(box_window, row, MENU_LEFT_PADDING, menu_options[option_index]);
           }
           //$ wattroff
           //$ IF-ELSE like above
           /* Stop coloring assignments by grade                              */
           if ((grade * 100.0f) >= 90.0f) /* A */
              wattroff(box_window, COLOR_PAIR(GREEN_COLOR_PAIR)); //$
           else
           if ((grade * 100.0f) >= 80.0f) /* B */
              wattroff(box_window, COLOR_PAIR(BLUE_COLOR_PAIR));
           else
           if ((grade * 100.0f) >= 70.0f); /* C */
           else
           if ((grade * 100.0f) >= 60.0f) /* D */
              wattroff(box_window, COLOR_PAIR(YELLOW_COLOR_PAIR));
           else
              wattroff(box_window, COLOR_PAIR(RED_COLOR_PAIR));
       }
       
       wrefresh(box_window); 
       choice = wgetch(box_window);

       switch(toupper(choice))
       {
          case '\n':
             break;
          case KEY_UP:
             if (highlight > 0)
             {
                highlight--;
                if (highlight < top_option_index) {
                   top_option_index--;
                }
             }
             break;
          case KEY_DOWN:
             if (highlight < options_count - 1)
             {
                highlight++;
                if (highlight >= top_option_index + max_visible_options) {
                   top_option_index++;
                }
             }
             break;
          case 'N':
             break;
          case 'D':
             free_strings(menu_options, options_count);
             delete_assignment(p_course->file_name, p_assignments[highlight].name);
             p_assignments = get_file_assignments(p_course->file_name);
getch();
             menu_options = assignments_to_strings(p_assignments, options_count - 1, p_course->file_name);
             break;
          case 'Q':
             continue_picking = 0;
             break; 
          default:
             choice = 0;
             break;
       }
    } while (continue_picking);

    delwin(box_window);
    curs_set(1);
    return choice;
}

/* Get an array of output strings corresponding to a course list */
char **courses_to_strings(course *p_courses, int number_courses)
{
   int current_id = 0;

   // Allocate memory for array of string pointers
   char **course_strings = (char **)malloc(number_courses * sizeof(char *));
   if (course_strings == NULL) {
       return NULL;
   }
    
   for (int i = 0; i < number_courses; i++)
   {
      // Allocate memory for the string
      course_strings[i] = (char *)malloc(71 * sizeof(char));
      if (course_strings[i] == NULL) {
         // Free previously allocated memory on failure
         for (int j = 0; j < i; j++) {
             free(course_strings[j]);
         }
         free(course_strings);
         return NULL;
      }
        
      p_courses[i].id = current_id++;

      // Name: left-aligned in 30 characters
      char name_field[31];
      snprintf(name_field, sizeof(name_field), "%-30s", 
                                                      p_courses[i].course_name);
        
      // Course number: left-aligned in 10 characters
      char number_field[11];
      snprintf(number_field, sizeof(number_field), "%-10s", 
                                                    p_courses[i].course_number);
        
      // Instructor: left-aligned in 20 characters
      char instructor_field[21];
      snprintf(instructor_field, sizeof(instructor_field), "%-20s", 
                                                       p_courses[i].instructor);
        
      // Calculate the course grade
      float grade = calculate_current_grade(p_courses[i].file_name, 0);
        
      // Grade: format as " 99.00%"
      char grade_field[8];
      snprintf(grade_field, sizeof(grade_field), "  %5.2f%%", grade);
        
      // Combine all fields
      snprintf(course_strings[i], 71, "%s %s %s %s", 
               name_field, number_field, instructor_field, grade_field);
   }
    
   return course_strings;
}

/* Get an array of output strings corresponding to a assignments list */
char **assignments_to_strings(assignment *p_assignments, int assignments_count, const char *p_filename)
{
   int current_assignment = 0;
   assignment *p_assignment;
   char *current_color;
   char *completed;
   float current_grade;
   char *date_str;

   // Allocate memory for array of string pointers
   char **assignment_strings = (char **)malloc(assignments_count * sizeof(char *));
   if (assignment_strings == NULL) {
       return NULL;
   }
    
   for (int i = 0; i < assignments_count; i++)
   {
      // Allocate memory for the string
      assignment_strings[i] = (char *)malloc(71 * sizeof(char));
      if (assignment_strings[i] == NULL) {
         // Free previously allocated memory on failure
         for (int j = 0; j < i; j++) {
             free(assignment_strings[j]);
         }
         free(assignment_strings);
         return NULL;
      }
   }

   for (p_assignment = p_assignments; p_assignment - p_assignments < assignments_count; p_assignment++)
   {
      /* Display yes or no based on completed flag */
      if (p_assignment->completed == true)
         completed = "Yes";
      else
         completed = "No";

      /* Determine color of grade record */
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
      
      /* Create date string */
      snprintf(date_str, sizeof(date_str), "%02d/%02d", p_assignment->completion_date.month, p_assignment->completion_date.day);

      /* Avoid dividing by zero */
      if (p_assignment->total_points <= 0.0f)
         current_grade = 0.0f;
      else 
         current_grade = (p_assignment->earned_points / p_assignment->total_points) * 100.0f;

      snprintf(assignment_strings[current_assignment], 71, "%5s %-30s %6.2f/%6.2f (%6.2f%%) %-3s",
               date_str,  /* Date */
               p_assignment->name,  /* Name */
               p_assignment->earned_points, p_assignment->total_points,
                  current_grade,  /* Score */
               completed);

      current_assignment++;

      // /* Print the assignment rows */
      // printf("\n| %s%2d%s | %s%5s%s | %s%-30s%s | %s%6.2f/%6.2f (%6.2f%%)%s | %s%-3s%s       |",
      //  current_color, p_assignment->id,   COLOR_RESET,  /* ID */
      //  current_color, date_str,           COLOR_RESET,  /* Date */
      //  current_color, p_assignment->name, COLOR_RESET,  /* Name */
      //  current_color, p_assignment->earned_points, p_assignment->total_points,
      //     current_grade, COLOR_RESET,                   /* Score */
      //  current_color, completed,          COLOR_RESET); /* Completed */
   }
    
   return assignment_strings;
}

// Helper function to free the allocated memory
void free_strings(char **strings, int number_strings)
{
   if (free_strings == NULL) return;
    
   for (int i = 0; i < number_strings; i++) {
      free(strings[i]);
   }
   free(strings);
}

/* Uses promts to create a new course and produces the finished course */
void m_create_course()
{
   const int TOP_BORDER_ROW = 0;             // Row for the top border
   const int TITLE_ROW = 2;                  // Row for the title
   const int TITLE_LEFT_PADDING = 32;         // Column for the title
   const int MENU_SEPARATOR_ROW = 4;         // Row for the separator line below the title
   const int MENU_START_ROW = MENU_SEPARATOR_ROW + 2; // Row where the first menu item starts (5)
   const int MENU_HEADERS_START = MENU_SEPARATOR_ROW + 1;
   const int MENU_LEFT_PADDING = 2;          // Column for the menu items
   const int FOOTER_TEXT_ROW_OFFSET = 1;     // Offset from height to print footer text
   const int BOTTOM_BORDER_ROW_OFFSET = 3;   // Offset from height for the bottom border (height - 3)
   const int LINE_VERTICAL_OFFSET = 2;       // Height reduction for vertical lines (height - 2)

   WINDOW *box_window;
   int choice = 0;
   int highlight = 0;
   int current_option;
   int continue_picking = 1;
   int width;
   int height;
   int top_option_index = 0;
   int max_visible_options;
   int option_index;
   int    options_count  = count_courses();
   int    row;
   course *p_courses       = get_courses();
   char   **menu_options = courses_to_strings(p_courses, options_count);

   course new_course;
   char   confirm_save;
   int    course_count,
          input_valid;

   if (COLS > PREFERRED_MENU_WIDTH && LINES > PREFERRED_MENU_HEIGHT)
   {
      height = PREFERRED_MENU_HEIGHT;
      width  = PREFERRED_MENU_WIDTH;
   }
   else
   {
      height = LINES;
      width  = COLS;
   }

   box_window = newwin(height, width, 0, 0);
   keypad(box_window, TRUE);

   werase(box_window);
      
   /* Horizontal Lines (and the box itself) */
   mvwhline (box_window, TOP_BORDER_ROW,                    0,                  ACS_HLINE, width);
   wattron  (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwprintw(box_window, TITLE_ROW,                         TITLE_LEFT_PADDING, "%s",      "CREATE COURSE");
   wattroff (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwhline (box_window, MENU_SEPARATOR_ROW,                1,                  ACS_HLINE, width - MENU_LEFT_PADDING);
   mvwhline (box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,                  ACS_HLINE, width);

   /* Vertical Lines */
   mvwvline (box_window, TOP_BORDER_ROW, 0,         ACS_VLINE, height - LINE_VERTICAL_OFFSET);
   mvwvline (box_window, TOP_BORDER_ROW, width - 1, ACS_VLINE, height - LINE_VERTICAL_OFFSET);

   /* Corners */
   mvwaddch(box_window, TOP_BORDER_ROW,                    0,         ACS_ULCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,         ACS_LLCORNER);
   mvwaddch(box_window, TOP_BORDER_ROW,                    width - 1, ACS_URCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, width - 1, ACS_LRCORNER);

   mvwprintw(box_window, MENU_SEPARATOR_ROW + 2, MENU_LEFT_PADDING, "Course Name:   ");
   mvwprintw(box_window, MENU_SEPARATOR_ROW + 4, MENU_LEFT_PADDING, "Instructor:    ");
   mvwprintw(box_window, MENU_SEPARATOR_ROW + 6, MENU_LEFT_PADDING, "Course Number: ");
   
   wrefresh(box_window);
   
   strncpy(new_course.course_name,   get_user_string(sizeof(new_course.course_name),   MENU_SEPARATOR_ROW + 2, MENU_LEFT_PADDING + 15), sizeof(new_course.course_name));
   strncpy(new_course.instructor,    get_user_string(sizeof(new_course.instructor),    MENU_SEPARATOR_ROW + 4, MENU_LEFT_PADDING + 15), sizeof(new_course.instructor));
   strncpy(new_course.course_number, get_user_string(sizeof(new_course.course_number), MENU_SEPARATOR_ROW + 6, MENU_LEFT_PADDING + 15), sizeof(new_course.course_number));

   /* Assign file name */
   sprintf(new_course.file_name, "save-files/%s-assignments.bin", new_course.course_name);
   replace_spaces(new_course.file_name, '_');

   werase(box_window);
   
   /* Horizontal Lines (and the box itself) */
   mvwhline (box_window, TOP_BORDER_ROW,                    0,                  ACS_HLINE, width);
   wattron  (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwprintw(box_window, TITLE_ROW,                         TITLE_LEFT_PADDING, "%s",      "CREATE COURSE");
   wattroff (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwhline (box_window, MENU_SEPARATOR_ROW,                1,                  ACS_HLINE, width - MENU_LEFT_PADDING);
   mvwhline (box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,                  ACS_HLINE, width);
   
   /* Vertical Lines */
   mvwvline (box_window, TOP_BORDER_ROW, 0,         ACS_VLINE, height - LINE_VERTICAL_OFFSET);
   mvwvline (box_window, TOP_BORDER_ROW, width - 1, ACS_VLINE, height - LINE_VERTICAL_OFFSET);
   
   /* Corners */
   mvwaddch(box_window, TOP_BORDER_ROW,                    0,         ACS_ULCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,         ACS_LLCORNER);
   mvwaddch(box_window, TOP_BORDER_ROW,                    width - 1, ACS_URCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, width - 1, ACS_LRCORNER);
   
   mvwprintw(box_window, MENU_SEPARATOR_ROW + 2, MENU_LEFT_PADDING, "Do you want to save this course to your courses list? (Y/N): ");
   
   wrefresh(box_window);

   noecho();
   do
   {
      choice = wgetch(box_window);
   } while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N');
   echo();

   
   
   /* Save or discard depending on user selection */
   if (choice == 'y' || choice == 'Y' )
   {
      p_courses    = get_courses();
      course_count = count_courses();
      p_courses    = realloc(p_courses, (course_count + 1) * sizeof(course));
      
      p_courses[course_count] = new_course;
      course_count++;

      save_courses(p_courses, course_count);
   }
}

/* Get a string of a specific size */
char *get_user_string(int string_length, int y_cord, int x_cord)
{
   WINDOW *string_window;
   char *input_string;
   char *current_char;
   int current_choice;
   int continue_input = 1;
   int iterator = 0;
    
   noecho();

   string_window = newwin(1, string_length, y_cord, x_cord);
   wattron(string_window, A_UNDERLINE);
    
   if ((input_string = (char *)malloc(string_length * sizeof(char))) == NULL)
   {
      printf("\n\nERROR: An error occurred in get_string().");
      printf(  "\n       Unable to allocate memory for the string.");
      printf(  "         Program is aborting.");
      exit  (1);
   }
    
   for (current_char = input_string; current_char - input_string < string_length; current_char++)
   {
      *current_char = ' ';
   }
   current_char--;
   *current_char = '\0';
   current_char = input_string;
    
   mvwaddstr(string_window, 0, 0, input_string);
   wmove(string_window, 0, 0);
    
   while (continue_input && (current_choice = wgetch(string_window)) != ERR)
   {
      if (current_choice == '\n' || current_choice == '\r')
      {
         continue_input = 0;
      }
      else if (current_choice == KEY_BACKSPACE || current_choice == 127)
      {
         if (current_char - input_string > 0)
         {
            current_char--;
            *current_char = ' ';
         }
      }
      else
      {
         if (current_char - input_string < string_length - 1)
         {
            *current_char = current_choice;
            current_char++;
         }
      }
      mvwaddstr(string_window, 0, 0, input_string);
      wmove(string_window, 0, current_char - input_string);
      wrefresh(string_window);
   }
    
   current_char = input_string + string_length - 1;
    
   while (*current_char == ' ')
   {
      current_char--;
   }
    
   current_char++;
   *current_char = '\0';
   wattroff(string_window, A_UNDERLINE);
   wmove(string_window, 0, 0);
   for (iterator = 0; iterator < string_length; iterator++)
   {
      waddch(string_window, ' ');
   }
   mvwaddstr(string_window, 0, 0, input_string);
   wrefresh(string_window);

   echo();

   return input_string;

}

/* Edits courses  */
void m_edit_course(int course_index)
{
   const int TOP_BORDER_ROW = 0;             // Row for the top border
   const int TITLE_ROW = 2;                  // Row for the title
   const int TITLE_LEFT_PADDING = 32;         // Column for the title
   const int MENU_SEPARATOR_ROW = 4;         // Row for the separator line below the title
   const int MENU_START_ROW = MENU_SEPARATOR_ROW + 2; // Row where the first menu item starts (5)
   const int MENU_HEADERS_START = MENU_SEPARATOR_ROW + 1;
   const int MENU_LEFT_PADDING = 2;          // Column for the menu items
   const int FOOTER_TEXT_ROW_OFFSET = 1;     // Offset from height to print footer text
   const int BOTTOM_BORDER_ROW_OFFSET = 3;   // Offset from height for the bottom border (height - 3)
   const int LINE_VERTICAL_OFFSET = 2;       // Height reduction for vertical lines (height - 2)
   
   WINDOW *box_window;
   int choice = 0;
   int highlight = 0;
   int current_option;
   int continue_picking = 1;
   int width;
   int height;
   int top_option_index = 0;
   int max_visible_options;
   int option_index;
   int    options_count  = count_courses();
   int    row;
   course *p_courses       = get_courses();
   char   **menu_options = courses_to_strings(p_courses, options_count);
   
   char   continue_str,
   new_course_name[31],
   new_course_number[11],
   new_instructor[21],
   user_choice;    
   course *p_editing_course;
   int    number_courses;
   //  input_valid;

   if(p_courses == NULL)
   {
      wgetch(box_window);
   }
   
   number_courses = count_courses();
   
   
   if (COLS > PREFERRED_MENU_WIDTH && LINES > PREFERRED_MENU_HEIGHT)
   {
      height = PREFERRED_MENU_HEIGHT;
      width  = PREFERRED_MENU_WIDTH;
   }
   else
   {
      height = LINES;
      width  = COLS;
   }
   
   box_window = newwin(height, width, 0, 0);
   keypad(box_window, TRUE);
   
   werase(box_window);
   
   /* Horizontal Lines (and the box itself) */
   mvwhline (box_window, TOP_BORDER_ROW,                    0,                  ACS_HLINE, width);
   wattron  (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwprintw(box_window, TITLE_ROW,                         TITLE_LEFT_PADDING, "%s",      "EDIT COURSE");
   wattroff (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwhline (box_window, MENU_SEPARATOR_ROW,                1,                  ACS_HLINE, width - MENU_LEFT_PADDING);
   mvwhline (box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,                  ACS_HLINE, width);
   
   /* Vertical Lines */
   mvwvline (box_window, TOP_BORDER_ROW, 0,         ACS_VLINE, height - LINE_VERTICAL_OFFSET);
   mvwvline (box_window, TOP_BORDER_ROW, width - 1, ACS_VLINE, height - LINE_VERTICAL_OFFSET);
   
   /* Corners */
   mvwaddch(box_window, TOP_BORDER_ROW,                    0,         ACS_ULCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,         ACS_LLCORNER);
   mvwaddch(box_window, TOP_BORDER_ROW,                    width - 1, ACS_URCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, width - 1, ACS_LRCORNER);
   
   mvwprintw(box_window, MENU_SEPARATOR_ROW + 2, MENU_LEFT_PADDING, "Edit Course Name:   ");
   mvwprintw(box_window, MENU_SEPARATOR_ROW + 4, MENU_LEFT_PADDING, "Edit Instructor:    ");
   mvwprintw(box_window, MENU_SEPARATOR_ROW + 6, MENU_LEFT_PADDING, "Edit Course Number: ");
   
   wrefresh(box_window);
   
   p_editing_course = get_course_by_id(p_courses, number_courses, course_index);
   if(p_editing_course == NULL)
   {
      wgetch(box_window);
   }
   strncpy(p_editing_course->course_name,   get_user_string(sizeof(p_editing_course->course_name),   MENU_SEPARATOR_ROW + 2, MENU_LEFT_PADDING + 15 + 5), sizeof(p_editing_course->course_name));
   strncpy(p_editing_course->instructor,    get_user_string(sizeof(p_editing_course->instructor),    MENU_SEPARATOR_ROW + 4, MENU_LEFT_PADDING + 15 + 5), sizeof(p_editing_course->instructor));
   strncpy(p_editing_course->course_number, get_user_string(sizeof(p_editing_course->course_number), MENU_SEPARATOR_ROW + 6, MENU_LEFT_PADDING + 15 + 5), sizeof(p_editing_course->course_number));
   
   save_courses(p_courses, number_courses);
   free(p_courses);
   
   return;
}