#include "gtlib.h"

/******************************************************************************/
/*                             Test Driver Main                               */
/******************************************************************************/
int main()
{
   int final_result = 0,
       success_count = 0;
    /* Run each test sequentially (1-8)                                       */
       if (test_empty_list())
       {
          success_count++;
          printf("\n1. test_empty_list: PASSED!");
       }
       else
          printf("\n1. test_empty_list: FAILED");
    
    return final_result;
}