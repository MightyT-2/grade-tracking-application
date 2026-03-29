#include "gtlib.h"
#include "gtlib-tests.h"

/******************************************************************************/
/*                             Test Driver Main                               */
/******************************************************************************/
int main()
{
<<<<<<< HEAD
   int final_result  = 0, /* Final result of all unit tests                   */
       success_count = 0; /* Count of successful unit tests                   */

   if (test_empty_list())
   {
      success_count++;
      printf("\n1. test_empty_list       : PASSED!");
   }
   else
      printf("\n1. test_empty_list       : FAILED");
   
   if (test_same_list())
   {
      success_count++;
      printf("\n2. test_same_list        : PASSED!");
   }
   else
      printf("\n2. test_same_list        : FAILED");

   if (test_diff_num_list())
   {
      success_count++;
      printf("\n3. test_diff_num_list    : PASSED!");
   }
   else
      printf("\n3. test_diff_num_list    : FAILED");
=======
   int success_count = 0;
   
   /* Run each test sequentially (1-8)                                       */
   if (test_diff_num_list())
   {
      success_count++;
      printf("Test diff letters list succeeded\n");
   }
   else
   {
      printf("Test diff letters list failed\n");
   }

>>>>>>> Dev

   if (test_large_list())
   {
      success_count++;
<<<<<<< HEAD
      printf("\n4. test_large_list       : PASSED!");
   }
   else
      printf("\n4. test_large_list       : FAILED");
   
   if (test_reverse_list())
   {
      success_count++;
      printf("\n5. test_reverse_list     : PASSED!");
   }
   else
      printf("\n5. test_reverse_list     : FAILED");

   if (test_diff_letters_list())
   {
      success_count++;
      printf("\n6. test_diff_letters_list: PASSED!");
   }
   else
      printf("\n6. test_diff_letters_list: FAILED");
   
   if (test_ordered_list())
   {
      success_count++;
      printf("\n7. test_ordered_list     : PASSED!");
   }
   else
      printf("\n7. test_ordered_list     : FAILED");
   
   if (test_repositioning_middle())
   {
      success_count++;
      printf("\n8. test_twice_list       : PASSED!");
   }
   else
      printf("\n8. test_twice_list       : FAILED");

   if (success_count == 8)
      final_result = 0;
   else
      final_result = 1;

   return final_result;
}
=======
      printf("Test large list succeeded\n");
   }
   else
   {
      printf("Test large list failed\n");
   }
   
   printf("Success rate: %d/%d\n", success_count, 2);
   
   return !(success_count == 2);
}
>>>>>>> Dev
