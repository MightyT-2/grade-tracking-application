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
   course course_list[] = {
      {
         id:            0,
         course_name:   "Course name 1",
         file_name:     "",
         instructor:    "Instructor",
         course_number: "AA 000",
         course_grade:  90.0f,
      },
      {
         id:            1,
         course_name:   "Course name 2",
         file_name:     "",
         instructor:    "Instructor",
         course_number: "BB 000",
         course_grade:  90.0f,
      },
      {
         id:            2,
         course_name:   "Course name 3",
         file_name:     "",
         instructor:    "Instructor",
         course_number: "CC 000",
         course_grade:  90.0f,
      },
   };
   
   sort_courses(course_list, sizeof(course_list) / sizeof(*course_list));
   
   return course_list[0].id == 0 && course_list[1].id == 1 &&
                                                         course_list[2].id == 2;
}

/******************************************************************************/
/*                Test that sorting twice gives the same result               */
/******************************************************************************/
/* Ethan Black                                                                */
int test_twice_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}
