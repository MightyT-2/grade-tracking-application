#include "gtlib.h"
#include <stdio.h>
#include <stdlib.h>

#define PASSED TRUE
#define FAILED FALSE

/******************************************************************************/
/*                      Test sorting with an empty list                       */
/******************************************************************************/
/* Joseph McCurdy                                                             */
int test_empty_list()
{
    int number_courses = 1,
        result; /* Test result */
    course *p_course,
           *p_course_list,
           **p_p_course_list = &p_course_list,
           temp_course,
           *test_pointer_1,
           *test_pointer_2;
    printf("\ntest");

    if ((p_course_list = (course *)malloc(number_courses * sizeof(course))) == NULL)
    {
       printf("\n\nERROR: An error occurred in get_courses().");
       printf(  "\n       Unable to allocate memory for the course list.");
       printf(  "         Program is aborting.");
       exit  (EXIT_FAILURE);
    }
    
    printf("\np_course_list: %d", p_course_list);
    test_pointer_1 = p_course_list;
    
    add_course(p_p_course_list, &number_courses, temp_course);
    *p_course_list = *(p_course_list + 1);
    sort_courses(p_course_list, number_courses);

    printf("\np_course_list: %d", p_course_list);
    test_pointer_2 = p_course_list;

    if (test_pointer_1 == test_pointer_2)
       result = PASSED;
    else
       result = FAILED;
    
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
/*                Test sorting a course that's already in order               */
/******************************************************************************/
/* Ethan Black                                                                */
int test_ordered_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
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