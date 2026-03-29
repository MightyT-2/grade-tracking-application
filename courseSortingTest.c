#include "gtlib.h"
#include <stdio.h>
#include <string.h>
#include <ncursesw/curses.h>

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
/* Hannah Eniola                                                              */
int test_diff_letters_list()
{
           int counter            = 0, /* Counts the number of courses        */
           num_of_courses         = 6, /* The number of courses in the list   */
           result                 = 0; /* Test result (zero = failure,        */
                                       /*    nonzero = success)               */
    course test_diff_lettering[6],     /* The list of courses                 */
           *p_test_diff_lettering = test_diff_lettering; 
                                       /* Pointer to every course in the list */

    /* Initalize the id of the courses                                        */
    do
    {
        test_diff_lettering[counter].id = counter + 1;
        counter += 1;
    }
    while (counter < num_of_courses);
    
    /* Course 1 - AR 303                                                      */
    strcpy(test_diff_lettering[0].course_name,  "Advanced Drawing");
    strcpy(test_diff_lettering[0].file_name, "Advanced Drawing-assignments.bin");
    strcpy(test_diff_lettering[0].instructor, "Mrs. Jones");
    strcpy(test_diff_lettering[0].course_number, "AR 303");
    test_diff_lettering[0].course_grade  = 0.0;

    /* Course 2 - CS 303                                                      */
    strcpy(test_diff_lettering[1].course_name,  "Database I");
    strcpy(test_diff_lettering[1].file_name, "Database I-assignments.bin");
    strcpy(test_diff_lettering[1].instructor, "Dr. Sparks");
    strcpy(test_diff_lettering[1].course_number, "CS 303");
    test_diff_lettering[1].course_grade  = 0.0;
    
    /* Course 3 - MA 303                                                      */
    strcpy(test_diff_lettering[2].course_name,  "Linear Algebra");
    strcpy(test_diff_lettering[2].file_name, "Linear Algebra-assignments.bin");
    strcpy(test_diff_lettering[2].instructor, "Mr. Skutt");
    strcpy(test_diff_lettering[2].course_number, "MA 303");
    test_diff_lettering[2].course_grade  = 0.0;

     /* Course 4 - BA 303                                                     */
    strcpy(test_diff_lettering[3].course_name,  "Macroeconomics");
    strcpy(test_diff_lettering[3].file_name, "Macroeconomics-assignments.bin");
    strcpy(test_diff_lettering[3].instructor, "Mr. Johnson");
    strcpy(test_diff_lettering[3].course_number, "BA 303");
    test_diff_lettering[3].course_grade  = 0.0;

     /* Course 5 - PE 303                                                     */
    strcpy(test_diff_lettering[4].course_name,  "Coaching Soccer");
    strcpy(test_diff_lettering[4].file_name, "Coaching Soccer-assignments.bin");
    strcpy(test_diff_lettering[4].instructor, "Mr. Sellars");
    strcpy(test_diff_lettering[4].course_number, "PE 303");
    test_diff_lettering[4].course_grade  = 0.0;

    /* Course 6 - EN 303                                                      */
    strcpy(test_diff_lettering[5].course_name,  "British Literature");
    strcpy(test_diff_lettering[5].file_name, "British Literature-assignments.bin");
    strcpy(test_diff_lettering[5].instructor, "Mr. Miller");
    strcpy(test_diff_lettering[5].course_number, "EN 303");
    test_diff_lettering[5].course_grade  = 0.0;
    
    /* Sort the courses                                                       */        
    sort_courses(p_test_diff_lettering, num_of_courses);

    /* Check if the courses are sorted correctly                              */
    counter = 0;
    while(counter < num_of_courses - 1)
    {
        if(strcmp(test_diff_lettering[counter].course_number, test_diff_lettering[counter+1].course_number) > 0)
            result = 1;
        counter++;
    }
    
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