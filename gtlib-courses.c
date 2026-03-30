#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
//#include <menu.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

/******************************************************************************/
/* Adds a course to a course list, keeping sorted order; returns the index of */
/*                             of the new course                              */
/******************************************************************************/
int add_course(course **p_p_course_list, int *p_course_count, course new_course)
{
   int new_course_index;
   
   /* Reallocate memory for the list of courses                                 */
   if ((*p_p_course_list = (course *)realloc(*p_p_course_list,
                                             ++*p_course_count * sizeof(course))) == NULL)
   {
      endwin();
      printf("\n\nERROR: An error occurred in add_course().");
      printf(  "\n       Unable to reallocate the course list memory.");
      printf(  "\n       Program is aborting.");
      exit  (EXIT_FAILURE);
   }
   
   /* Add the new course to the course list                                   */
   new_course_index = *p_course_count - 1;
   (*p_p_course_list)[new_course_index] = new_course;
   
   /* Reposition the added course                                             */
   reposition_course(*p_p_course_list, *p_course_count, &new_course_index);
   
   return new_course_index;
}

/******************************************************************************/
/*  Repositions the specified course, so that it is in order with the other   */
/*                                  courses                                   */
/******************************************************************************/
void reposition_course(course *p_course_list, int course_count, int *p_course_index)
{
   course temp_course; /* Temporary course for data swapping                  */
   
   /* Perform insert sort on the course at the index                          */
   while (*p_course_index >= 1 &&
          strcmp(p_course_list[*p_course_index - 1].course_number,
                 p_course_list[*p_course_index    ].course_number) > 0)
   {
      temp_course                        = p_course_list[*p_course_index - 1];
      p_course_list[*p_course_index - 1] = p_course_list[*p_course_index    ];
      p_course_list[*p_course_index    ] = temp_course;
      --*p_course_index;
   }
   
   /* Perform insert sort on the course at the index, the opposite direction  */
   while (*p_course_index < course_count - 1 &&
          strcmp(p_course_list[*p_course_index    ].course_number,
                 p_course_list[*p_course_index + 1].course_number) > 0)
   {
      temp_course                        = p_course_list[*p_course_index + 1];
      p_course_list[*p_course_index + 1] = p_course_list[*p_course_index    ];
      p_course_list[*p_course_index    ] = temp_course;
      ++*p_course_index;
   }
   return;
}

/******************************************************************************/
/*                   Ensure the courses are in proper order                   */
/******************************************************************************/
void sort_courses(course *p_course_list, int course_count)
{
   int current_course_index,  /* The index of the current course              */
       adjusted_course_index; /* The course index of a course adjusted by     */
                              /* course repositioning                         */
   
   for (current_course_index = 0; current_course_index < course_count;
                                                         current_course_index++)
   {
      adjusted_course_index = current_course_index;
      reposition_course(p_course_list, current_course_index + 1,
                                                        &adjusted_course_index);
      if (adjusted_course_index > current_course_index)
         current_course_index = adjusted_course_index;
   }
   return;
}

/******************************************************************************/
/*                     Count the courses in a save file                       */
/******************************************************************************/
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

/******************************************************************************/
/*                Get a list of courses from a course save file               */
/******************************************************************************/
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
   
   /* Ensure the courses are in proper order, in the event of an old file or  */
   /* file modified by another program                                        */
   sort_courses(p_courses, number_courses);
   
   return p_courses;
}

/******************************************************************************/
/*       Save a list of courses to a file (overwrites pre-existing data)      */
/******************************************************************************/
void save_courses(course *p_course_list, int number_courses)
{
   FILE   *p_course_file; /* Points to the course save file                   */
   course *p_course;      /* Points to every course in the list               */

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

/******************************************************************************/
/*                   Get a course from a list using its ID                    */
/******************************************************************************/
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
/*                              Create a course                               */
/******************************************************************************/
void create_course()
{
   course new_course,   /* The newly created course                           */
          *p_courses;   /* Points to a list of courses                        */
   char   confirm_save; /* User choice to confirm saving the course           */
   int    course_count, /* Counts the number of courses in the list           */
          input_valid;  /* User input validation flag                         */

   printf("\n\nPlease enter the following information:");

   printf("\n  Course Name: ");
   get_string(new_course.course_name, sizeof(new_course.course_name));

   printf("  Instructor: ");
   get_string(new_course.instructor, sizeof(new_course.instructor));

   printf("  Course Number: ");
   get_string(new_course.course_number, sizeof(new_course.course_number));

   /* Assign file name                                                        */
   sprintf(new_course.file_name, "save-files/%s-assignments.bin", new_course.course_name);
   replace_spaces(new_course.file_name, '_');

   /* Get the user choice to save or discard the course                       */
   do
   {
      printf("\nDo you want to save this course to your courses list? (Y/N): ");
      get_user_option(&confirm_save);

      if (!(input_valid = strchr("YN", confirm_save) != NULL))
         printf("Invalid: Please enter either \"Y\" or \"N\".");
   }
   while (!input_valid);

   /* Save or discard depending on user choice                                */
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
   
   return;
}

/******************************************************************************/
/*                      Display the courses in a list                         */
/******************************************************************************/
void display_courses(course *p_courses, int number_of_elements, int reassign_ids)
{
   int    current_id = 1;    /* Iterates through each course in the list      */
   course *p_current_course; /* Points to the current course                  */
   char   *current_color;    /* Grade color of the current course             */
   float  course_grade;      /* Grade number of the current course            */
   
   qsort(p_courses, number_of_elements, sizeof(course), coursenamecmp);

   if(number_of_elements > 0)
   {
      printf("\n+----+--------------------------------+----------------------+------------+--------+");
      printf("\n| ID | Name                           | Instructor           | Number     | Grade  |");
      printf("\n+----+--------------------------------+----------------------+------------+--------+");

      for (p_current_course = p_courses; p_current_course - p_courses < number_of_elements; p_current_course++)
      {
         course_grade = calculate_current_grade(p_current_course->file_name, 0);

         /* Determine color of grade record                                   */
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

         /* Assign IDs                                                        */
         if (reassign_ids)
            p_current_course->id = current_id++;

         /* Print course data                                                 */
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
   
   return;
}

/******************************************************************************/
/*                           Edit courses in a list                           */
/******************************************************************************/
void edit_courses(int id)
{
   char   continue_str,          /* User choice to continue or quit editing   */
          new_course_name[31],   /* Newly chosen name for a course            */
          new_course_number[11], /* Newly chosen number for a course          */
          new_instructor[21],    /* Newly chosen instructor for a class       */
          user_choice;           /* User menu option flag                     */
   course *p_courses,            /* Points to the list of courses             */
          *p_editing_course;     /* Points to the course being edited         */
   int    number_courses;        /* The number of courses in the list         */
   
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

         /* Loop editing courses until stop editing is selected               */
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

/******************************************************************************/
/*                    Delete a course for a list of courses                   */
/******************************************************************************/
void delete_course(course *p_course_list, int *p_number_courses, int target_id)
{
   course *p_course;        /* Points to every course in the list             */
   course *p_course_target; /* Points to the course to be deleted             */

   p_course_target = get_course_by_id(p_course_list, *p_number_courses, target_id);

   for (p_course = p_course_target; (p_course - p_course_list) < *p_number_courses - 1; p_course++)
   {
      *p_course = *(p_course + 1);
   }

   (*p_number_courses)--;

   return;
}

// /* Get an array of output strings corresponding to a course list */
// char **courses_to_strings(course *p_courses, int number_courses)
// {
//    int current_id = 0;

//    // Allocate memory for array of string pointers
//    char **course_strings = (char **)malloc(number_courses * sizeof(char *));
//    if (course_strings == NULL) {
//        return NULL;
//    }
    
//    for (int i = 0; i < number_courses; i++)
//    {
//       // Allocate memory for the string
//       course_strings[i] = (char *)malloc(71 * sizeof(char));
//       if (course_strings[i] == NULL) {
//          // Free previously allocated memory on failure
//          for (int j = 0; j < i; j++) {
//              free(course_strings[j]);
//          }
//          free(course_strings);
//          return NULL;
//       }
        
//       p_courses[i].id = current_id++;

//       // Name: left-aligned in 30 characters
//       char name_field[31];
//       snprintf(name_field, sizeof(name_field), "%-30s", 
//                                                       p_courses[i].course_name);
        
//       // Course number: left-aligned in 10 characters
//       char number_field[11];
//       snprintf(number_field, sizeof(number_field), "%-10s", 
//                                                     p_courses[i].course_number);
        
//       // Instructor: left-aligned in 20 characters
//       char instructor_field[21];
//       snprintf(instructor_field, sizeof(instructor_field), "%-20s", 
//                                                        p_courses[i].instructor);
        
//       // Calculate the course grade
//       float grade = calculate_current_grade(p_courses[i].file_name, 0);
        
//       // Grade: format as " 99.00%"
//       char grade_field[8];
//       snprintf(grade_field, sizeof(grade_field), "  %5.2f%%", grade);
        
//       // Combine all fields
//       snprintf(course_strings[i], 71, "%s %s %s %s", 
//                name_field, number_field, instructor_field, grade_field);
//    }
    
//    return course_strings;
// }

void m_edit_course(int course_index)
{
   abort(); // FIXME
   return;
}

char *get_user_string(int string_length, int y_cord, int x_cord)
{
   abort(); // FIXME
   return NULL;
}
