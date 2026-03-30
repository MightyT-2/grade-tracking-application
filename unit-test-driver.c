#include "gtlib.h"
#include "gtlib-tests.h"

#define UNIT_TEST_COUNT (sizeof(unit_tests) / sizeof(*unit_tests))

struct unit_test {
   int        (*test_function)();
   const char *p_name;
};
typedef struct unit_test UNIT_TEST;

UNIT_TEST unit_tests[] = {
   {test_bad_course_count,       "test_bad_course_count"},
   {test_same_list,              "test_same_list"},
   {test_diff_num_list,          "test_diff_num_list"},
   {test_large_list,             "test_large_list"},
   {test_reverse_list,           "test_reverse_list"},
   {test_diff_letters_list,      "test_diff_letters_list"},
   {test_ordered_list,           "test_ordered_list"},
   {test_repositioning_middle,   "test_repositioning_middle"},
};

/******************************************************************************/
/*                             Test Driver Main                               */
/******************************************************************************/
int main()
{
   int       success_count = 0;    /* Count of successful unit tests          */
   int       succeeded;            /* Whether the current test passes         */
   UNIT_TEST *p_current_unit_test; /* Pointer to the current unit test        */
   
   for (p_current_unit_test = unit_tests;
        p_current_unit_test - unit_tests < UNIT_TEST_COUNT;
        p_current_unit_test++)
   {
      succeeded = p_current_unit_test->test_function();
      if (succeeded)
         success_count++;
      printf("\n%3d. [%s] %s", (int) (p_current_unit_test - unit_tests) + 1,
             succeeded ? "PASS" : "\x1b[1;31mFAIL\x1b[0m",
             p_current_unit_test->p_name);
   }
   
   if (success_count != UNIT_TEST_COUNT)
      printf("\n\n\x1b[1;31m%d test(s) failed.\x1b[0m",
             (int) UNIT_TEST_COUNT - success_count);
   
   printf("\n");
   return !(success_count == UNIT_TEST_COUNT);
}
