#ifndef GTLIB_H
#define GTLIB_H

/******************************************************************************/
/* Program types                                                              */
/******************************************************************************/
/* A date in MM/DD format */
typedef struct
{
   int month;
   int day;
}
date;

/* An assignment */
typedef struct
{
   int   id;
   int   was_completed;
   date  completion_date;
   char  name[31];
   float earned_points;
   float total_points;
   int   completed;
}
assignment;

/* Pointer to a comparison function */
typedef int (*compare_function)(assignment*, assignment*);

/******************************************************************************/
/* Helper functions                                                           */
/******************************************************************************/
assignment create_assignment  (int id, int month, int day, char *name, float earned_points, float total_points);

/******************************************************************************/
/******************************************************************************/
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
int get_assignment_index(int id, assignment *p_assignments, int num_assignments);
   /* Finds the index of the assignments with a given ID                      */
float get_all_points_received(assignment *p_assignments, int num_assignments);
   /* Get the total number of points received so far in the class             */
float get_all_points_possible(assignment *p_assignments, int num_assignments);
   /* Get the total number of points possible so far in the class             */

/******************************************************************************/
<<<<<<< HEAD
/******************************************************************************/
=======
/* Target grade management functions                                          */
/******************************************************************************/
int set_target_grade();
   /* Save the user's target class grade                                      */
float get_target_grade();
   /* Get the user's target grade percentage                                  */
void calculate_points_needed();
   /* Calculate how many points are needed to achieve the target grade        */
int get_assignment_index(int id, assignment *p_assignments, int num_assignments);
   /* Finds the index of the assignments with a given ID                      */
float get_all_points_received(assignment *p_assignments, int num_assignments);
   /* Get the total number of points received so far in the class             */
float get_all_points_possible(assignment *p_assignments, int num_assignments);
   /* Get the total number of points possible so far in the class             */


assignment *find_assignment(assignment *p_assignment_list, char assignment_name[]);

>>>>>>> ee51fa2 (Allowed the user to set a target grade)
void edit_assignments();

void edit_name(assignment *p_edit_assignment, char new_name[]);

void edit_completion_date(assignment *p_edit_assignment, date new_date);

void edit_earned_points(assignment *p_edit_assignment, float new_earned_points);

void edit_total_points(assignment *p_edit_assignment, float new_total_points);

void delete_assignments(assignment *p_edit_assignment);

/******************************************************************************/
/* Sorting functions                                                          */
/******************************************************************************/
void sort(assignment *array, int number_elements, compare_function *compars, int cmplen);
   /* Sort array of assignments by an array of comparison functions */

/******************************************************************************/
/* Comparison functions                                                       */
/******************************************************************************/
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
int gradepcmp    (assignment *a1, assignment *a2);
   /* Compare assignments by grade percent */


/******************************************************************************/
/* Calculate current grade                                                    */
/******************************************************************************/
void calculate_current_grade();
   /* calculate the average of current grade */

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

assignment *assignment_filter(assignment *p_assignment_array, int array_length, int is_complete);