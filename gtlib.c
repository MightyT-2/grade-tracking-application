#include <string.h>
#include "gtlib.h"

struct assignment create_assignment(int month, int day, char *name, float earned_points, float total_points)
{
    struct assignment a;

    a.completion_date.month = month;
    a.completion_date.day   = day;
    strcpy(a.name, name);
    a.earned_points         = earned_points;
    a.total_points          = total_points;

    return a;
}

void sort_assignments(struct assignment *p_assignments)
{
    
}
