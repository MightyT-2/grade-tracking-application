#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
//#include <menu.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

/**********************************************************************/
/*          Remove leading and trailing spaces from a string.         */
/**********************************************************************/
char *trim_spaces(char *p_name) {
   char *start = p_name;
   char *end;

   /* Skip leading spaces                                             */
   while (isspace((unsigned char)*start))
   {
      start++;
   }

   /* If all characters are spaces, make it an empty string           */
   if (*start == '\0') 
   {
      *p_name = '\0';
   }
   else
   {
      /* Find the end of the string                                   */
      end = start + strlen(start) - 1;
      while (end > start && isspace((unsigned char)*end))
      {
         end--;
      }
   
      /* Create a new null terminator                                 */
      *(end + 1) = '\0';
   
      /* Move nonspaces to the beginning of the string                */
      memmove(p_name, start, end - start + 2);
   }

   return p_name;
}

/**********************************************************************/
/*              Replace spaces with a specified character             */
/**********************************************************************/
char *replace_spaces(char *str, char sub)
{
   char *c;

   while ((c = strchr(str, ' ')) != NULL)
      *c = sub;

   return str;
}
/**********************************************************************/
/*                      Get character user option                     */
/**********************************************************************/
void get_user_option(char *in)
{
   char buffer[10]; /* Input buffer                                   */

   sscanf(fgets(buffer, sizeof(buffer), stdin), " %c", in);
   *in = toupper(*in);
}

/**********************************************************************/
/*  Get int from user. Returns whether an int was successfully read   */
/**********************************************************************/
int get_int(int *in)
{
   char buffer[20]; /* Input buffer */

   return sscanf(fgets(buffer, sizeof(buffer), stdin), "%d", in);
}

/**********************************************************************/
/* Get float from user. Returns whether a float was successfully read */
/**********************************************************************/
int get_float(float *in)
{
   char buffer[20]; /* Input buffer                                   */

   return sscanf(fgets(buffer, sizeof(buffer), stdin), "%f", in);
}

/**********************************************************************/
/*         Get string from user. Returns the passed in string         */
/**********************************************************************/
char *get_string(char *in, int max_len)
{
   char buffer[200]; /* Input buffer                                  */

   trim_spaces(fgets(buffer, sizeof(buffer), stdin))[max_len - 1] = '\0';
   return strncpy(in, buffer, max_len - 1);
}

/**********************************************************************/
/*        Get the user's target grade and save it into a file         */
/**********************************************************************/
int set_target_grade()
{
   float target_grade;     /* The user's target grade                 */
   FILE  *tgt_grade_file;  /* Points to target grade file             */
   int   success_flag = 0; /* Tells if the grade was saved or not     */
   int   input_valid;      /* Target grade input from the user        */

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

/******************************************************************************/
/*                   Get the user's target grade percentage                   */
/******************************************************************************/
float get_target_grade()
{
   float target_grade;     /* The user's target grade                         */
   FILE  *tgt_grade_file;  /* Points to the file storing the target grade     */

   tgt_grade_file = fopen(TGT_GRADE_FILE_NAME, "rb");
   fread(&target_grade, sizeof(float), 1, tgt_grade_file);

   return target_grade;
}

/*********************************************************************************/
/*       Calculate the number of points needed to achieve the target grade       */
/*********************************************************************************/
void calculate_points_needed(const char *p_assignments_filename)
{
   int   input_valid;       /* User input validation flag                        */
   char  menu_selection;    /* Any of the user's menu selections                 */       
   int   asgmt_id;          /* ID of the assignment in question                  */
   float asgmt_point_value; /* Number of points the assigment is worth           */
   float points_remaining;  /* Number of points remaining in the course          */
   float points_needed;     /* Number of points needed for the target grade      */
   float current_total;     /* Number of points achieved in the course so far    */
   float current_possible;  /* Number of possible points in the course so far    */

   assignment target_assignment;
   assignment *p_assignments = get_file_assignments(p_assignments_filename); 
                            /* Points to the list of assignments                 */
   int        number_asgmts  = count_assignments(p_assignments_filename);
                            /* Number of saved assignments                       */
   float      target_grade   = get_target_grade() / 100.0f;
                            /* Student's grade goal as a decimal                 */

   /* Calculate the number of points possible and points achieved so far         */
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
         /* Calculate the points needed for one assignment;                      */
         /*    Loop until the user gives a valid answer                          */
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
         /*    assignment to achieve the target grade                            */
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
               /* Manually input the remaining point in the course               */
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
         /*    the semester to achieve the target grade                          */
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
   return;
}
/******************************************************************************/
/*                        Compare two assignment IDs                          */
/******************************************************************************/
int idcmp(assignment *p_assignment1, assignment *p_assignment2)
{
   return p_assignment1->id - p_assignment2->id;
}

/******************************************************************************/
/*                       Compare two assignment names                         */
/******************************************************************************/
int namecmp(assignment *p_assignment1, assignment *p_assignment2)
{
   return strcmp(p_assignment1->name, p_assignment2->name);
}

/******************************************************************************/
/*                        Compare two assignment dates                        */
/******************************************************************************/
int datecmp(assignment *p_assignment1, assignment *p_assignment2)
{
   int result; /* Store compare result                                        */

   /* Compare month first and if zero then compare day                        */
   return (result = p_assignment1->completion_date.month - p_assignment2->completion_date.month) != 0 ? 
           result : p_assignment1->completion_date.day   - p_assignment2->completion_date.day;
}

/******************************************************************************/
/*                   Compare two assignment earned points                     */
/******************************************************************************/
int gradecmp(assignment *p_assignment1, assignment *p_assignment2)
{
   return p_assignment1->earned_points - p_assignment2->earned_points;
}

/******************************************************************************/
/*                 Compare two assignment total point values                  */
/******************************************************************************/
int pointvaluecmp(assignment *p_assignment1, assignment *p_assignment2)
{
   return p_assignment1->total_points - p_assignment2->total_points;
}

/******************************************************************************/
/*                  Compare two assignment grade percentages                  */
/******************************************************************************/
int gradepcmp(assignment *p_assignment1, assignment *p_assignment2)
{
   float grade1 = p_assignment1->earned_points / p_assignment1->total_points; 
      /* Grade percent for first assignment */
   float grade2 = p_assignment2->earned_points / p_assignment2->total_points; 
      /* Grade percent for second assignment */

   return grade1 < grade2 ? -1 : grade1 > grade2 ? 1 : 0;
}

/******************************************************************************/
/*                          Compare two course names                          */
/******************************************************************************/
int coursenamecmp(const void *course1, const void *course2)
{
   return strcmp(((course*)course1)->course_name, ((course*)course2)->course_name);
}

/******************************************************************************/
/*                    Calculate current grade for a course                    */
/******************************************************************************/
float calculate_current_grade(const char *p_assignments_filename, int print_output)
{
   int        number_assignments;    /* Total assignments in a course         */
   assignment *assignment_array;     /* Points to an array of assignments     */
   float      total_earned   = 0.0f; /* Total points earned in a course       */
   float      total_possible = 0.0f; /* Total possible points in a course     */
   float      percentage;            /* Course grade as a percentage          */

   number_assignments = count_assignments(p_assignments_filename);
   
   /* Check if there are no assignments in the course                         */
   if (number_assignments == 0)
   {
      if (print_output)
      {
         printf("\nNo assignments found. Please add assignments first.\n");
      }
      return 0;
   }

   /* Load assignments from a file into an array                              */
   assignment_array = get_file_assignments(p_assignments_filename);
   if (assignment_array == NULL)
   {
      if (print_output)
      {
         printf("\nAn Error has occured.\n");
      }
      return 0;
   }

   /* Sum all earned and total points                                         */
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

   /* Calculate course grade percentage                                        */
   percentage = (total_earned / total_possible) * 100.0f;

   if (print_output)
   {
      printf("\n Total Earned Points : %.2f", total_earned);
      printf("\n Total Possible Points : %.2f", total_possible);
      printf("\n Current Grade : %.2f \n\n", percentage);
   }
   

   free(assignment_array);

   return percentage;
}

// /******************************************************************************/
// /*                   Free the allocated memeory of a string                   */
// /******************************************************************************/
// void free_strings(char **strings, int number_strings)
// {
//    if (free_strings == NULL) return;
    
//    for (int i = 0; i < number_strings; i++) {
//       free(strings[i]);
//    }
//    free(strings);
//    return;
// }
