#include "gtlib.h"
<<<<<<< HEAD
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSED TRUE
#define FAILED FALSE
=======
#include "gtlib-tests.h"
#include <stdlib.h>
#include <string.h>
>>>>>>> Dev

/******************************************************************************/
/*                      Tests sorting with an empty list                      */
/******************************************************************************/
/* Joseph McCurdy                                                             */
int test_empty_list()
{
    int number_courses = 1, /* Number of courses                              */
        result;             /* Test result                                    */

    course *p_course_list,  /* Points to the list of courses                  */
           **p_p_course_list = &p_course_list,
                            /* Points to the pointer to the list of courses   */
           p_temp_course,     /* Temporary course for testing                   */
           *test_pointer_1, /* First pointer for comparison                   */
           *test_pointer_2; /* Second pointer for comparison                  */

    if ((p_course_list = (course *)malloc(number_courses * sizeof(course))) == NULL)
    {
       printf("\n\nERROR: An error occurred in get_courses().");
       printf(  "\n       Unable to allocate memory for the course list.");
       printf(  "         Program is aborting.");
       exit  (EXIT_FAILURE);
    }
    
    p_temp_course.id = 1;
    test_pointer_1 = p_course_list;
    
    add_course(p_p_course_list, &number_courses, p_temp_course);
    *p_course_list = *(p_course_list + 1);
    sort_courses(p_course_list, number_courses);

    test_pointer_2 = p_course_list;

    if (test_pointer_1->id == test_pointer_2->id)
       result = PASSED;
    else
       result = FAILED;
    
    return result;
}

/******************************************************************************/
/*        Tests sorting with a list of exactly similar course numbers         */
/******************************************************************************/
/* Joseph McCurdy                                                             */
int test_same_list()
{
    int number_courses = 0, /* Number of courses                              */
        result = PASSED,    /* Test result                                    */
        index = 1;          /* Course loop index                              */
     
    course *p_course_list,  /* Points to the list of courses                  */
           *p_course,       /* Points to every course                         */
           temp_course;     /* Temporary course for testing                   */
    


    p_course_list = (course *)calloc(1, sizeof(course));
    strcpy(p_course_list->course_number, "CS 352");
    p_course_list->id = number_courses + 1;
    number_courses++;

    for (p_course = p_course_list; number_courses <= 5; p_course++)
    {
        strcpy(temp_course.course_number, "CS 352");
        temp_course.id = number_courses + 1;
        add_course(&p_course_list, &number_courses, temp_course);
    }

    sort_courses(p_course_list, number_courses);

    for (p_course = p_course_list; index < number_courses && result == PASSED; p_course++)
    {
        if (strcmp(p_course->course_number, "CS 352") != 0 || p_course->id != index)
            result = FAILED;
        index++;
    }

    return result;
}

/******************************************************************************/
/*          Tests sorting with similar letters but different numbers          */
/******************************************************************************/
/* Timothy Powell                                                             */
int test_diff_num_list()
{
   int    course_count,    /* The count of courses                            */
          course_iterator, /* A course index                                  */
          result         = TRUE;
                           /* Test result (zero = failure, nonzero = success) */
   course *p_course_list = create_diff_num_list(&course_count);
                           /* A pointer to the list of courses                */
   
   sort_courses(p_course_list, course_count);
   
   for (course_iterator = 1; course_iterator < course_count; course_iterator++)
      if (strcmp(p_course_list[course_iterator].course_number,
                 p_course_list[course_iterator - 1].course_number) < 0)
         result = 0;
   
   return result;
}

/******************************************************************************/
/*                  Tests sorting a large number of courses                   */
/******************************************************************************/
/* Timothy Powell                                                             */
int test_large_list()
{
   int    course_count,    /* The count of courses                            */
          course_iterator, /* A course index                                  */
          result         = TRUE;
                           /* Test result (zero = failure, nonzero = success) */
   course *p_course_list = create_large_course_list(&course_count);
                           /* A pointer to the list of courses                */
   
   sort_courses(p_course_list, course_count);
   
   for (course_iterator = 1; course_iterator < course_count; course_iterator++)
      if (strcmp(p_course_list[course_iterator].course_number,
                 p_course_list[course_iterator - 1].course_number) < 0)
         result = 0;
   
   return result;
}

/******************************************************************************/
/*               Tests sorting a list that is in reverse order                */
/******************************************************************************/
/* Hannah Eniola                                                              */
int test_reverse_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
/*         Tests sorting with similar numbers but different lettering         */
/******************************************************************************/
/* Hannah Eniola                                                              */
int test_diff_letters_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
<<<<<<< HEAD
/*                 Test sorting a list that's already in order                */
=======
/*            Tests sorting a course list that's already in order             */
>>>>>>> Dev
/******************************************************************************/
/* Ethan Black                                                                */
int test_ordered_list()
{
   int    current_course,   /* The index of a course                          */
          result = TRUE;    /* Test result (zero = failure, nonzero           */
                            /* = success)                                     */
   course course_list[] = { /* A list of courses, for testing with            */
      {
         id:            0,
         course_number: "AA 000",
      },
      {
         id:            1,
         course_number: "BB 000",
      },
      {
         id:            2,
         course_number: "CC 000",
      },
   };
   
   /* Run the main part of the test: sort the list                            */
   sort_courses(course_list, sizeof(course_list) / sizeof(*course_list));
   
   /* Test whether the list is in order                                       */
   for (current_course = 0;
        current_course < sizeof(course_list) / sizeof(*course_list);
        current_course++)
      if (course_list[current_course].id != current_course)
      {
         result = FALSE;
         break;
      }
   
   return result;
}

/******************************************************************************/
/*           Tests repositioning a course in the middle of the list           */
/******************************************************************************/
/* Ethan Black                                                                */
int test_repositioning_middle()
{
   int    course_index = 1, /* The index of the course to reposition          */
          current_course,   /* The index of a course                          */
          result = TRUE;    /* Test result (zero = failure, nonzero           */
                            /* = success)                                     */
   course course_list[] = { /* A list of courses, for testing with            */
      {
         id:            0,
         course_number: "AA 000",
      },
      {
         id:            3,
         course_number: "DD 000",
      },
      {
         id:            1,
         course_number: "BB 000",
      },
      {
         id:            2,
         course_number: "CC 000",
      },
   };
   
   /* Run the main part of the test: reposition the course middle             */
   reposition_course(course_list, sizeof(course_list) / sizeof(*course_list),
                     &course_index);
   
   /* Test whether the list is in order                                       */
   for (current_course = 0;
        current_course < sizeof(course_list) / sizeof(*course_list);
        current_course++)
      if (course_list[current_course].id != current_course)
      {
         result = FALSE;
         break;
      }
   
   /* Test whether the course index moved according to the repositioning      */
   result = result && course_index == 3;
   
   return result;
}
