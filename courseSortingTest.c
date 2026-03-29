#include "gtlib.h"

/******************************************************************************/
/*                      Test sorting with an empty list                       */
/******************************************************************************/
/* Joseph McCurdy                                                             */
int test_empty_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
/*         Test sorting with a list of exactly similar course numbers         */
/******************************************************************************/
/* Joseph McCurdy                                                             */
int test_same_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
/*           Test sorting with similar letters but different numbers          */
/******************************************************************************/
/* Timothy Powell                                                             */
int test_diff_num_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
/*                  Test sorting a large number of courses                    */
/******************************************************************************/
/* Timothy Powell                                                             */
int test_large_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
/*                Test sorting a list that is in reverse order                */
/******************************************************************************/
/* Hannah Eniola                                                              */
int test_reverse_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
/*          Test sorting with similar numbers but different lettering         */
/******************************************************************************/
/* Hannah Eniola            c                                                 */
int test_diff_letters_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
/*             Test sorting a course list that's already in order             */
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
/*           Test repositioning a course in the middle of the list            */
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
