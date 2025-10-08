#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "gtlib.h"

int main()
{
    printf("Hello, world!\n");

    srand(time(NULL));
    int number_elements = 40;
    assignment assignments[40];
    for (assignment *p = assignments; p - assignments < number_elements; p++)
    {
        char str[16];
        char *c;
        for (c = str; c - str < 15; c++)
            *c = rand() % ('z' - 'a' + 1) + 'a';
        *c = 0;
        *p = create_assignment(rand() % 12 + 1, rand() % 28 + 1, str, 0.0f, 0.0f);
        printf("%2d %2d %s\n", p->completion_date.month, p->completion_date.day, p->name);
    }
    printf("\n");

    sort(assignments, number_elements);
    
    printf("sorted:\n");
    for (assignment *p = assignments; p - assignments < number_elements; p++)
        printf("%2d %2d %s\n", p->completion_date.month, p->completion_date.day, p->name);
    printf("\n");

    return 0;
}
