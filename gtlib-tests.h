#ifndef GTLIB_TESTS_H
#define GTLIB_TESTS_H
/******************************************************************************/
/*                        Test Functions                                      */
/******************************************************************************/
int test_empty_list              ();
   /* Tests sorting with an empty list                                        */
int test_same_list               ();
   /* Tests sorting with a list of exactly similar course numbers             */
int test_diff_num_list           ();
   /* Tests sorting with similar letters but different numbers                */
int test_large_list              ();
   /* Tests sorting a large number of courses                                 */
int test_reverse_list            ();
   /* Tests sorting a list that is in reverse order                           */
int test_diff_letters_list       ();
   /* Tests sorting with similar numbers but different lettering              */
int test_ordered_list            ();
   /* Tests sorting a course list that's already in order                     */
int test_repositioning_middle    ();
   /* Tests repositioning a course in the middle of the list                  */
course *create_diff_num_list     (int *p_course_count);
   /* Generates a list of courses with the same course letters but different  */
   /* numbers                                                                 */
course *create_large_course_list (int *p_course_count);
   /* Generates a large number of courses                                     */
#endif
