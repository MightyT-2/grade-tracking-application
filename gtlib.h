#ifndef GTLIB_H
#define GTLIB_H

struct date
{
    int month;
    int day;
};

struct assignment
{
    struct date completion_date;
    char        name[50];
    float       earned_points;
    float       total_points;
};

struct assignment create_assignment(int month, int day, char *name, float earned_points, float total_points);

void              sort_assignments (struct assignment *p_assignments);

#endif
