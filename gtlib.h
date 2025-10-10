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

assignment create_assignment(int month, int day, char *name, float earned_points, float total_points);

assignment get_assignment();

assignment *find_assignment(assignment *p_assignment_list, char assignment_name[]);

void edit_assignments();

void edit_name(assignment *p_edit_assignment, char new_name[]);

void edit_completion_date(assignment *p_edit_assignment, date new_date);

void edit_earned_points(assignment *p_edit_assignment, float new_earned_points);

void edit_total_points(assignment *p_edit_assignment, float new_total_points);

void delete_assignments();

#endif
