#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "gtlib.h"

assignment create_assignment(int month, int day, char *name, float earned_points, float total_points)
{
    assignment a;

    a.completion_date.month = month;
    a.completion_date.day   = day;
    strcpy(a.name, name);
    a.earned_points         = earned_points;
    a.total_points          = total_points;

    return a;
}

void       quicksort (assignment *low, assignment *high);
assignment *partition(assignment *low, assignment *high);
void       swap      (assignment *x,   assignment *y);
int        compare   (assignment a,    assignment b);

void sort(assignment *array_start, int number_elements)
{
    /* seed the random number generator */
    srand    (time(NULL));

    /* call the recursive sort function */
    quicksort(array_start, array_start + number_elements - 1);
}

void quicksort(assignment *low, assignment *high)
{
    /* keep recursing when low pointer is lower than high pointer */
    if (low < high)
    {
        /* get the pivot */
        assignment *pivot = partition(low, high);

        /* recursively sort to the left and the right of the pivot */
        quicksort(low, pivot - 1);
        quicksort(pivot + 1, high);
    }
}

assignment *partition(assignment *low, assignment *high)
{
    /* get a pivot at random and swap it to the end */
    assignment *p = low + (rand() % (high - low));
    if (p != high)
        swap(p, high);

    
    assignment *i = low;
    for (assignment *j = low; j < high; j++)
        /* swap elements if value of j is less than value of high */
        if (compare(*j, *high) <= 0)
            swap(i++, j);

    /* swap the pivot to its sorted position */
    swap(i, high);
    return i;
}

void swap(assignment *x, assignment *y)
{
    assignment temp;
    temp = *x;
    *x   = *y;
    *y   = temp;
}

int compare(assignment a, assignment b)
{
    int x;
    return (x = a.completion_date.month - b.completion_date.month) != 0 ? x : 
           (x = a.completion_date.day   - b.completion_date.day)   != 0 ? x : 
            strcmp(a.name, b.name);
}
