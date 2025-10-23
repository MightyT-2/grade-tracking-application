#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "gtlib.h"

int main(int argc, char const *argv[])
{
  srand(time(NULL));

  assignment a1 = create_assignment(9, 14, "assignment1", 90, 100);
  assignment a2 = create_assignment(8, 12, "assignment2", 75, 80);

  printf("%d\n", pointvaluecmp(&a1, &a1));
  
  return 0;
}
