void edit_courses()
{
   char   continue_str,
          new_string[31],
          new_course_number[7],
          user_choice;    
   course *p_courses,
          *p_editing_course;
   int    array_length,
          id,
          number_courses;
   
   p_courses  = get_courses();
   number_courses = count_courses();

   display_courses(course p_courses, number_courses);
   
   /* Get a valid course id to edit */
   do
   {
      printf("\nEnter the id of the course you want to edit (Enter 0 to cancel): ");
      if (get_int(&id) && id >= 0 && id <= array_length)
      {
         if (id == 0)
         {
            free(p_courses);
            return;
         }
      }
      printf("Invalid id.");
   } while (id < 0);

   /* Set the course to edit */
   p_editing_course = get_course_by_id(p_courses, number_courses, id);

   /* Loop editing courses until stop editing is selected */
   do
   {
      display_courses(p_courses, number_courses);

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
            get_string(new_string, sizeof(new_string));
            if (strcmp(new_string, "cancel") != 0)
            {
               strcpy(p_editing_course->course_name, new_string);
               printf("\nSuccess! The name was changed.");
            }
            break;
         case 'B':
            printf("Enter the new instructor name (Enter \"cancel\" to cancel): ");
            get_string(new_string, sizeof(new_string));
            if (strcmp(new_string, "cancel") != 0)
            {
               strcpy(p_editing_course->instructor, new_string);
               printf("\nSuccess! The instructor was changed.");
            }
            break;
         case 'C':
            printf("Enter the new instructor name (Enter \"cancel\" to cancel): ");
            get_string(new_course_number, sizeof(new_course_number));
            if (strcmp(new_course_number, "cancel") != 0)
            {
               strcpy(p_editing_course->instructor, new_course_number);
               printf("\nSuccess! The course number was changed.");
            }
            break;
         case 'D':
            do
            {
               printf("Are you sure you want to delete the course? (Y/N): ");
               get_user_option(&choice);
               switch (choice)
               {
                  case 'Y':
                     delete_course(p_courses, number_courses, id);
                     printf("\ncourse deleted successfully.\n");
                     free(p_courses);
                     return;
                  case 'N':
                     printf("\nDeletion canceled\n");
                     break;
                  default:
                     printf("Invalid: Please enter either \"Y\" or \"N\".");
               }
            }
            while (strchr("YN", choice) == NULL);
            break;
         case 'E':
            break;
         default:
            printf("\nInvalid menu option.\n");
      }
      display_courses(p_editing_course, 1);

      /* NOT SURE IF THIS IS STILL RELEVANT (OLD CODE)
      if (strchr("AG", user_choice) == NULL) Renaming and deleting manage saving differently
      {
         delete_course(courses_file, p_editing_course.name);
         save_file_course(courses_file, p_editing_course);
      }
      */
      do
      {
         printf(  "\nDo you want to continue editing or return to manage courses?");
         printf("\n\n  A - Continue editing");
         printf(  "\n  B - Return to manage courses");
         printf("\n\n >> ");
         get_user_option(&continue_str);
         switch (continue_str)
         {
            case 'A':
               break;
            case 'B':
               free(p_courses);
               break;
            default:
               printf("\nInvalid menu option.\n");
         }
      }
      while (continue_str != 'A' && continue_str != 'B');
   } while (continue_str == 'A' || user_choice != 'E');
   save_courses(p_courses, number_courses);
   return;
}


/* Delete a course */
void delete_course(course *p_course_list, int number_courses, int target_id)
{
   course *p_course;        /* Points to every course in the list */
   course *p_course_target; /* Points to the course to be deleted */

   p_course_target = get_course_by_id(p_course_list, number_courses, target_id);

   for (p_course = p_course_target; (p_course - p_course_list) < number_courses - 1; p_course++)
   {
      *p_course = *(p_course + 1);
   }
}

/* Display all courses and course information */
void display_courses(course *p_courses, int number_of_elements)
{
   int    current_id = 1;
   course *p_current_course;

   if(number_of_elements > 0)
   {
      printf("\n----------------------------------------------------------------------------------");
      printf("\n| ID | Name                 | Instructor           | Number     | Grade Size TBD |");
      printf("\n|--------------------------------------------------------------------------------|");

      for (p_current_course = p_courses; p_current_course - p_courses < number_of_elements; p_current_course++)
      {
         /* Assign IDs */
         p_current_course->id = current_id++;

         /* Print */
         printf("\n| %2d | %-20s | %-20s | %-10s | TBD |",
            p_current_course->id,
            p_current_course->course_name,
            p_current_course->instructor,
            p_current_course->course_number
         );
      }

      printf("\n----------------------------------------------------------------------------------");
   }
   else
   {
      printf("\nThere are no courses to display.");
   }
}
