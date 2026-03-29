#ifndef GTLIB_H
#define GTLIB_H

#define TGT_GRADE_FILE_NAME "save-files/target-grade.bin"
#define COURSE_FILE_NAME    "save-files/courses.bin"

#define TITLE_COLOR_PAIR  1
#define HEADER_COLOR_PAIR 2
#define GREEN_COLOR_PAIR  3
#define BLUE_COLOR_PAIR   4
#define YELLOW_COLOR_PAIR 5
#define RED_COLOR_PAIR    6

#define RED    "\x1b[31m"
#define GREEN  "\x1b[32m"
#define ORANGE "\x1b[33m"
#define BLUE   "\x1b[34m"
#define COLOR_RESET \
               "\x1b[0m"

#define PREFERRED_MENU_WIDTH  80
#define PREFERRED_MENU_HEIGHT 25

#define true  1
#define false 0

#include <ncursesw/ncurses.h>

/******************************************************************************/
/*                              Program Structs                               */
/******************************************************************************/
/* A course                                                                   */
typedef struct
{
   int   id;                /* Course's ID number                             */
   char  course_name[31],   /* Course's name                                  */
         file_name[60],     /* Name of the course's save file                 */
         instructor[21],    /* Name of the course's instructor                */
         course_number[11]; /* Course's course number                         */
   float course_grade;      /* Course grade percentage                        */
}
course;

/* A date in MM/DD format                                                     */
typedef struct
{
   int month; /* Month in numbered date format                                */
   int day;   /* day in numbered date format                                  */
}
date;

/* An assignment                                                              */
typedef struct
{
   int   id;              /* Assignment's ID number                           */
   date  completion_date; /* Date that the assignment is due                  */
   char  name[31];        /* Assignment's name                                */
   float earned_points;   /* Points that were earned                          */
   float total_points;    /* Points that are possible to earn                 */
   int   completed;       /* Assignment completion status (0 = No, 1 = Yes)   */
}
assignment;

/* Pointer to a comparison function                                           */
typedef int (*compare_function)(assignment*, assignment*);

/******************************************************************************/
/*                              Helper functions                              */
/******************************************************************************/
assignment create_assignment( int id,      int month,          int day,
                             char *name, float earned_points,float total_points);
   /* Create an assignment                                                    */
char       *trim_spaces     (char *p_name);
   /* Trim leading and trailing spaces from a string                          */
char       *replace_spaces  (char *str,   char sub);
   /* Replace spaces with secified character                                  */

/******************************************************************************/
/*                              Input functions                               */
/******************************************************************************/
void get_user_option ( char *in);
   /* Get character user option                                               */
int  get_int         (  int *in);
   /* Get an integer from the user                                            */
int  get_float       (float *in);
   /* Get a floating point number from the user                               */
char *get_string     ( char *in, int max_len);
   /* Get a string of characters from the user                                */
char *get_user_string(  int string_length, int y_cord, int x_cord);
   /* Get a string of a specific size from the user                           */

/******************************************************************************/
/*                         Data retrieval and display                         */
/******************************************************************************/
assignment get_assignment     ();
   /* Get an assignment from the user                                         */
void       display_assignments(assignment *p_assignments, int number_elements,
                                                          int reassign_ids);
   /* Display a table of the assignemnts                                      */
float calculate_current_grade(const char *assignments_file, int print_output);
   /* Calculate the average of current grade                                  */
int get_color(float course_grade);
   /* Get the color for a grade record based on the grade percentage          */
void curses_get_course_grade(course *p_course_list);
   /* Get the course grade                                                    */

/******************************************************************************/
/*                                   Menus                                    */
/******************************************************************************/
void manage_grades   (const char *p_assignments_filename);
   /* Manage grades for a course                                              */
void list_assignments(const char *p_assignments_filename);
   /* Process filtering, sorting and printing assignments                     */
void edit_assignments(const char *p_assignments_filename);
   /* Edit an assignment                                                      */

/******************************************************************************/
/*                       Save file management functions                       */
/******************************************************************************/
int        save_file_assignment (const char *p_assignments_filename,
                                 assignment new_assignment);
   /* Save a new assignment to the file                                       */
int        count_assignments    (const char *p_assignments_filename);
   /* Get the number of assignments saved in the file                         */
assignment *get_file_assignments(const char *p_assignments_filename);
   /* Get a pointer to an array of assignments from the file                  */
int        delete_assignment    (const char *p_assignments_filename,
                                 int        assignment_id);
   /* Delete the assignment with the given name from the file */

/******************************************************************************/
/*                      Course file management functions                      */
/******************************************************************************/
int    count_courses    ();
   /* Get the number of courses in the save file                              */
course *get_courses     ();
   /* Get the list of courses from the file                                   */
void   save_courses     (course *p_courses,     int number_courses);
   /* Save the list of courses to the file                                    */
course *get_course_by_id(course *p_course_list, int num_courses, int id);
   /* Get a pointer to the course of a given id in a list of courses          */

/******************************************************************************/
/*                      Target grade management functions                     */
/******************************************************************************/
int        set_target_grade            ();
   /* Save the user's target class grade                                      */
float      get_target_grade            ();
   /* Get the user's target grade percentage                                  */
void       calculate_points_needed     (const char *p_assignments_filename);
   /* Calculate how many points are needed to achieve the target grade        */
assignment get_assignment_by_id        (       int id,
                                        assignment *p_assignments, 
                                               int num_assignments);
   /* Find the assignment with a given ID                                     */
float      get_all_points_received     (assignment *p_assignments,
                                               int num_assignments);
   /* Get the total number of points received so far in the class             */
float      get_all_points_possible     (assignment *p_assignments,
                                               int num_assignments);
   /* Get the total number of points possible so far in the class             */
float      calculate_uncompleted_points(assignment *p_assignments,
                                               int num_assignments);
   /* Get the number of points available in uncompleted assignments           */

/******************************************************************************/
/*                        Assignment editing functions                        */
/******************************************************************************/
void edit_name           (assignment *p_edit_assignment,
                          const char *new_name);
   /* Edit an assignment's name                                               */
void edit_completion_date(assignment *p_edit_assignment,
                                date new_date);
   /* Edit an assignment's completion date                                    */
void edit_earned_points  (assignment *p_edit_assignment,
                               float new_earned_points);
   /* Edit an assignment's earned points                                      */
void edit_total_points   (assignment *p_edit_assignment,
                               float new_total_points);
   /* Edit an assignment's total points                                       */
void delete_assignments  (assignment *p_edit_assignment,
                                 int length);
   /* Delete an assignment in an array                                        */

/******************************************************************************/
/*                         Data manipulation functions                        */
/******************************************************************************/
assignment *assignment_filter(      assignment *p_assignment_array,
                                           int array_length,
                                           int is_complete,
                                           int *p_filtered_count);
   /* Filter assignments based on grade completion                            */
void       sort              (      assignment *p_assignment_array,
                                           int number_elements,
                              compare_function *p_compars,
                                           int cmplen);
   /* Sort array of assignments by an array of comparison functions           */

/******************************************************************************/
/*                            Comparison functions                            */
/******************************************************************************/
int idcmp        (assignment *p_assignment1, assignment *p_assignment2);
   /* Compare assignments by id                                               */
int namecmp      (assignment *p_assignment1, assignment *p_assignment2);
   /* Compare assignments by name                                             */
int datecmp      (assignment *p_assignment1, assignment *p_assignment2);
   /* Compare assignments by due date                                         */  
int gradecmp     (assignment *p_assignment1, assignment *p_assignment2);
   /* Compare assignments by earned grade                                     */
int pointvaluecmp(assignment *p_assignment1, assignment *p_assignment2);
   /* Compare assignments by total point value                                */
int gradepcmp    (assignment *p_assignment1, assignment *p_assignment2);
   /* Compare assignments by grade percent                                    */
int coursenamecmp(const void *course1,       const void *course2);
   /* Compare courses by name                                                 */

/******************************************************************************/
/*                                  Courses                                   */
/******************************************************************************/
void create_course    ();
   /* Use prompts to create a new course and produces the finished course     */
void display_courses  (course *p_courses, int number_of_elements,
                                          int reassign_ids);
   /* Display the list of courses in a table format                           */
void edit_courses     (int id);
   /* Edit courses                                                            */
void delete_course    (course *p_course_list, int *p_number_courses, int target_id);
   /* Delete a course from an array. Don't forget to decrement the number of  */
   /* assignments                                                             */
int  add_course       (course **p_p_course_list, int *p_course_count,
                       course new_course);
   /* Adds a course to a course list, keeping sorted order; returns the index */
   /* of the new course                                                       */
void reposition_course(course *p_course_list, int course_count,
                       int *p_course_index);
   /* Repositions the specified course, so that it is in order with the other */
   /* courses                                                                 */
void sort_courses     (course *p_course_list, int course_count);
   /* Ensure the courses are in proper order                                  */


int create_course_menu ();
char **courses_to_strings(course *p_courses, int number_courses);
// void free_strings(char **course_strings, int number_courses);
// char **assignments_to_strings(assignment *p_assignments, int assignments_count, const char *p_filename);
int create_assignment_menu (course *p_course);

void m_create_course();
void m_edit_course(int course_index);

void       quicksort (      assignment *p_low,         assignment *p_high,
                      compare_function *p_compars,            int cmplen);
   /* Recursive quicksort algorithm function */
assignment *partition(      assignment *p_low,         assignment *p_high,
                      compare_function *p_compars,            int cmplen);
   /* Partition array for recursion */
void       swap      (      assignment *p_assignment1, assignment *p_assignment2);
   /* Swap two assignments */
int        compare   (      assignment *p_assignment1, assignment *p_assignment2,
                      compare_function *p_compars,            int cmplen);
   /* Compare two assignments */

/***************************************************************/
/*                        TUI Functions                        */
/***************************************************************/

date curses_get_date(WINDOW *wind, int ycord, int xcord, char *prompt);
   /* Get a date from the user */
void curses_edit_date(WINDOW *wind, int ycord, int xcord, char *prompt, date *edit_date);
   /* Get a date from the user */
char *curses_get_string(WINDOW *wind, int ycord, int xcord, const char *prompt, int string_len);
   /* Get a string from the user */
void curses_edit_string(WINDOW *wind, int ycord, int xcord, const char *prompt, int string_len, char *edit_string);
   /* Allow the user to edit a string */
int curses_get_int(WINDOW *wind, int ycord, int xcord, const char *prompt, int max_int, bool allow_zero);
   /* Get an integer from the user */ //32,767
void curses_edit_int(WINDOW *wind, int ycord, int xcord, const char *prompt, int max_int, int *edit_int, bool allow_zero);
   /* Get an integer from the user */ //32,767
float curses_get_float(WINDOW *wind, int ycord, int xcord, const char *prompt, float max_float, int max_decimal);
   /* Get a float from the user */
void curses_edit_float(WINDOW *wind, int ycord, int xcord, const char *prompt, float max_float, int max_decimal, float *edit_float);
   /* Get a float from the user */
void curses_create_assignment(WINDOW *wind, char *file_name);
   /* Gets the specifications for a new assignment from the user */
void curses_edit_assignment(WINDOW *wind, assignment edit_assignment, char *file_name);
   /* Edits the specifications for an assignment from the user */
course curses_create_course(WINDOW *wind);
   /* Gets the specifications for a new course from the user */
void curses_edit_course(WINDOW *wind, course *edit_course);
   /* Edits the specifications for a course from the user*/
void curses_course_menu(WINDOW *wind);
   /* Displays the course menu                           */
void curses_sort_assignments(WINDOW *wind, assignment *p_assignment_list, int assignment_count);
   /* Sorts an array of assignments based on criteria that the user chooses */
void curses_assignment_menu(WINDOW *p_wind, course *p_course);
   /* Create a menu for the user to manipulate assignments */
void curses_calculate_grade(WINDOW *wind, assignment *p_assignment_list, int assignment_count);
   /* calculates and displays points needed for a grade target */
void curses_set_target_grade(WINDOW *wind);
   /* Sets target grade from the user     */

/***************************************************************/
/*                        Test Functions                       */
/***************************************************************/
int test_empty_list();
   /* Tests sorting with an empty list */
int test_same_list();
   /* Tests sorting with a list of exactly similar course numbers */
int test_diff_num_list();
   /* Tests sorting with similar letters but different numbers */
int test_large_list();
   /* Tests sorting a large number of courses*/
int test_reverse_list();
   /* Tests sorting a list that is in reverse order */
int test_diff_letters_list();
   /* Tests sorting with similar numbers but different lettering */
int test_ordered_list();
   /* Tests sorting a course that's already in order */
int test_twice_list();
   /* Tests that sorting twice gives the same result */
course *create_diff_num_list();
   /* Generates a list of courses with the same course letters but different numbers*/
course *create_large_course_list();
   /* Generates a large number of courses */
#endif
