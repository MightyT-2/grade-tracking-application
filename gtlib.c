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

void       swap      (assignment *x, assignment *y);
void       sort_r    (assignment *array_start, assignment *low, assignment *high);
assignment *partition(assignment *array_start, assignment *low, assignment *high);
int        compare   (assignment a, assignment b);

void sort(assignment *array_start, int number_elements)
{
    srand(time(NULL));
    sort_r(array_start, array_start, array_start + number_elements - 1);
}

void swap(assignment *x, assignment *y)
{
    assignment temp = *x;
    *x = *y;
    *y = temp;
}

void sort_r(assignment *array_start, assignment *low, assignment *high)
{
    if (low - high < 0)
    {
        assignment *pivot = partition(array_start, low, high);
        sort_r(array_start, low, pivot - 1);
        sort_r(array_start, pivot + 1, high);
    }
}

assignment *partition(assignment *array_start, assignment *low, assignment *high)
{
    assignment *p_pivot = low + (rand() % (high - low));
    if (p_pivot != high)
        swap(p_pivot, high);
    assignment v_pivot = *high;
    assignment *i = low;
    for (assignment *j = low; j - high < 0; j++)
        if (compare(*j, v_pivot) <= 0)
            swap(i++, j);
    swap(i, high);
    return i;
}

int compare(assignment a, assignment b)
{
    int x = a.completion_date.month - b.completion_date.month;
    return x != 0 ? x : (x = a.completion_date.day - b.completion_date.day) != 0 ? x : strcmp(a.name, b.name);
}
