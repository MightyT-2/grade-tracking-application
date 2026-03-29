#include "gtlib.h"
#include "gtlib-tests.h"
#include <stdlib.h>
#include <string.h>

/******************************************************************************/
/*                      Tests sorting with an empty list                      */
/******************************************************************************/
/* Joseph McCurdy                                                             */
int test_empty_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
    return result;
}

/******************************************************************************/
/*        Tests sorting with a list of exactly similar course numbers         */
/******************************************************************************/
/* Joseph McCurdy                                                             */
int test_same_list()
{
    int result; /* Test result (zero = failure, nonzero = success)            */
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
/*            Tests sorting a course list that's already in order             */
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
