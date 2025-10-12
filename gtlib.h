#ifndef GTLIB_H
#define GTLIB_H

typedef struct
{
    int month;
    int day;
}
date;

typedef struct
{
    date  completion_date;
    char  name[50];
    float earned_points;
    float total_points;
}
assignment;

assignment create_assignment  (int month, int day, char *name, float earned_points, float total_points);

assignment get_assignment     ();

void       display_assignments(assignment *array_start, int number_elements);

#endif
