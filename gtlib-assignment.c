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