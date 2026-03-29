#include "gtlib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSED TRUE
#define FAILED FALSE

/******************************************************************************/
/*                      Test sorting with an empty list                       */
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
/*         Test sorting with a list of exactly similar course numbers         */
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
/* Hannah Eniola                                                              */
int test_diff_letters_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
/*                 Test sorting a list that's already in order                */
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