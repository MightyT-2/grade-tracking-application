#include "gtlib.h"
#include <stdio.h>
#include <string.h>
#include <ncursesw/ncurses.h>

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
       int counter            = 0, /* Counts the number of courses            */
           num_of_courses     = 6, /* The number of courses in the list       */
           result             = 0; /* Test result (zero = failure,            */
                                   /*    nonzero = success)                   */
    course testReverseList[6],     /* The list of courses                     */
           *p_testReverseList = testReverseList; 
                                   /* Pointer to every course in the list     */

    do
    {
        testReverseList[counter].id = counter + 1;
        counter += 1;
    }
    while (counter < num_of_courses);
    
    /* Course 1 - Public Speaking                                             */
    strcpy(testReverseList[0].course_name,  "Public Speaking");
    strcpy(testReverseList[0].file_name, "Public Speaking-assignments.bin");
    strcpy(testReverseList[0].instructor, "Mr. Vance");
    strcpy(testReverseList[0].course_number, "SP 250");
    testReverseList[0].course_grade  = 0.0;

    /* Course 2 - Biblical Ethics                                             */
    strcpy(testReverseList[1].course_name,  "Biblical Ethics");
    strcpy(testReverseList[1].file_name, "Biblical Ethics-assignments.bin");
    strcpy(testReverseList[1].instructor, "Dr. Anderson");
    strcpy(testReverseList[1].course_number, "PR 411");
    testReverseList[1].course_grade  = 0.0;

    /* Course 3 - Statistics                                                  */
    strcpy(testReverseList[2].course_name,  "Statistics");
    strcpy(testReverseList[2].file_name, "Statistics-assignments.bin");
    strcpy(testReverseList[2].instructor, "Dr. Ordway");
    strcpy(testReverseList[2].course_number, "MA 326");
    testReverseList[2].course_grade  = 0.0;
    
    /* Course 4 -  Database I                                                 */
    strcpy(testReverseList[3].course_name,  "Database I");
    strcpy(testReverseList[3].file_name, "Database I-assignments.bin");
    strcpy(testReverseList[3].instructor, "Dr. Sparks");
    strcpy(testReverseList[3].course_number, "CS 303");
    testReverseList[3].course_grade  = 0.0;

    /* Course 5 -  Life of David                                              */
    strcpy(testReverseList[4].course_name,  "Life of David");
    strcpy(testReverseList[4].file_name, "Life of David-assignments.bin");
    strcpy(testReverseList[4].instructor, "Dr. Malack");
    strcpy(testReverseList[4].course_number, "BI 233");
    testReverseList[4].course_grade  = 0.0;

     /* Course 6 - UX/UI Design                                               */
    strcpy(testReverseList[5].course_name,  "UX/UI Design");
    strcpy(testReverseList[5].file_name, "UX/UI Design-assignments.bin");
    strcpy(testReverseList[5].instructor, "Mrs. Smith");
    strcpy(testReverseList[5].course_number, "AR 311");
    testReverseList[5].course_grade  = 0.0;
    
    /* Sort the courses                                                       */        
    sort_courses(p_testReverseList, num_of_courses);

    /* Check if the courses are sorted correctly                              */
    counter = 0;
    while(counter < num_of_courses - 1)
    {
        if(strcmp(testReverseList[counter].course_number, testReverseList[counter+1].course_number) > 0)
            result = 1;
        counter++;
    }
    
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