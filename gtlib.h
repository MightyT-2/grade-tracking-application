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

/******************************************************************************/
/* Save file management functions                                             */
/******************************************************************************/
int save_file_assignment (assignment new_assignment);
   /* Save a new assignment to the file */
int count_assignments    ();
   /* Get the number of assignments saved in the file */
assignment *get_file_assignments();
   /* Get a pointer to an array of assignments from the file */
int delete_assignment    (char *p_assignment_name);
   /* Delete the assignment with the given name from the file */



#endif
