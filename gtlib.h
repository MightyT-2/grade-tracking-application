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
   int   id;
   date  completion_date;
   char  name[31];
   float earned_points;
   float total_points;
   int   completed;
}
assignment;

assignment create_assignment  (int id, int month, int day, char *name, float earned_points, float total_points);

assignment get_assignment     ();

void       display_assignments(assignment *array_start, int number_elements);

/******************************************************************************/
/* Save file management functions                                             */
/******************************************************************************/
int save_file_assignment (assignment new_assignment);
   /* Save a new assignment to the file                                       */
int count_assignments    ();
   /* Get the number of assignments saved in the file                         */
assignment *get_file_assignments();
   /* Get a pointer to an array of assignments from the file                  */
int delete_assignment    (char *p_assignment_name);
   /* Delete the assignment with the given name from the file                 */


/******************************************************************************/
/* Target grade management functions                                          */
/******************************************************************************/
int set_target_grade();
   /* Save the user's target class grade                                      */
float get_target_grade();
   /* Get the user's target grade percentage                                  */
void calculate_points_needed();
   /* Calculate how many points are needed to achieve the target grade        */


assignment *find_assignment(assignment *p_assignment_list, char assignment_name[]);

void edit_assignments();

void edit_name(assignment *p_edit_assignment, char new_name[]);

void edit_completion_date(assignment *p_edit_assignment, date new_date);

void edit_earned_points(assignment *p_edit_assignment, float new_earned_points);

void edit_total_points(assignment *p_edit_assignment, float new_total_points);

void delete_assignments(assignment *p_edit_assignment);

void sort(assignment *array_start, int number_elements);

/*********************************************************/
/* Comparison functions                                  */
/*********************************************************/
int idcmp        (assignment *a1, assignment *a2);
   /* Compare assignments by id */
int namecmp      (assignment *a1, assignment *a2);
   /* Compare assignments by name */
int datecmp      (assignment *a1, assignment *a2);
   /* Compare assignments by due date */
int gradecmp     (assignment *a1, assignment *a2);
   /* Compare assignments by earned grade */
int pointvaluecmp(assignment *a1, assignment *a2);
   /* Compare assignments by total point value */

#endif
