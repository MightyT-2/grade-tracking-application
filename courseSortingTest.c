#include "gtlib.h"
#include <stdlib.h>
#include <string.h>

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
int test_diff_num_list()
{
    int result = 1;
    int course_count = 10;
    course *p_course_list = create_diff_num_list();
    int course_iterator;

    sort_courses(p_course_list, course_count);

    for (course_iterator = 1; course_iterator < course_count; course_iterator++)
    {
        if (strcmp(p_course_list[course_iterator].course_number, p_course_list[course_iterator - 1].course_number) < 0)
        {
            result = 0;
        }
    }
    
    return result;
}

/******************************************************************************/
/*                  Test sorting a large number of courses                    */
/******************************************************************************/
int test_large_list()
{
    int result = 1;
    int course_count = 100;
    course *p_course_list = create_large_course_list();
    int course_iterator;

    sort_courses(p_course_list, course_count);

    for (course_iterator = 1; course_iterator < course_count; course_iterator++)
    {
        if (strcmp(p_course_list[course_iterator].course_number, p_course_list[course_iterator - 1].course_number) < 0)
        {
            printf("here\n");
            result = 0;
        }
    }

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