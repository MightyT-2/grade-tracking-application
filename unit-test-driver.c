#include "gtlib.h"
#include "gtlib-tests.h"

/******************************************************************************/
/*                             Test Driver Main                               */
/******************************************************************************/
int main()
{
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


   if (test_large_list())
   {
      success_count++;
      printf("Test large list succeeded\n");
   }
   else
   {
      printf("Test large list failed\n");
   }
   
   printf("Success rate: %d/%d\n", success_count, 2);
   
   return !(success_count == 2);
}
