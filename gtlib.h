#ifndef GTLIB_H
#define GTLIB_H

typedef struct
{
    int month;
    int day;
}
date;

/* Proposition to add variables to make this link-list-able */
typedef struct
{
    date  completion_date;
    char  name[50];
    float earned_points;
    float total_points;
    /* -- proposed additions --                            */
    /* int is_first;                                       */
    /* int is_last                                         */
    /* assignment *p_next_assignment;                      */
}
assignment;

assignment create_assignment(int month, int day, char *name, float earned_points, float total_points);

assignment get_assignment();

assignment *find_assignment(assignment *p_assignment_list, char assignment_name[]);

void edit_name();
void edit_completion_date();
void edit_earned_points();
void edit_total_points();

#endif
