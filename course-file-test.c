#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "gtlib.h"

int main()
{
   int number_courses;
   int i;
   course *p_course_list;

   printf("Welcome to my course test file.");
   printf("\nHow many courses shall we make?   ");
   scanf("%d", &number_courses);

   p_course_list = (course *)malloc(sizeof(course) * number_courses);

   for (i = 0; i < number_courses; i++)
   {
      printf("\n\nCourse name:   ");
      scanf ("%s", p_course_list[i].course_name);
      printf("Instructor:    ");
      scanf ("%s", p_course_list[i].instructor);
      printf("Course number: ");
   }

   printf("\n\n");

   for (i = 0; i < number_courses; i++)
   {
      printf("\nCourse name:   %s", p_course_list[i].course_name);
      printf("\nCourse number: %s", p_course_list[i].course_number);
      printf("\nInstructor:    %s", p_course_list[i].instructor);
   }

   printf("\n\nTest complete.");

   return 0;
}