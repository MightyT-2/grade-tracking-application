#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
//#include <menu.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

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
#define COLOR_RESET  "\x1b[0m"

#define PREFERRED_MENU_WIDTH 80
#define PREFERRED_MENU_HEIGHT 25

int create_course_menu ()
{
    // --- Layout Constants (Replaces hardcoded numbers) ---
    const int TOP_BORDER_ROW = 0;             // Row for the top border
    const int TITLE_ROW = 2;                  // Row for the title
    const int TITLE_LEFT_PADDING = 32;         // Column for the title
    const int MENU_SEPARATOR_ROW = 4;         // Row for the separator line below the title
    const int MENU_START_ROW = MENU_SEPARATOR_ROW + 2; // Row where the first menu item starts (5)
    const int MENU_HEADERS_START = MENU_SEPARATOR_ROW + 1;
    const int MENU_LEFT_PADDING = 2;          // Column for the menu items
    const int FOOTER_TEXT_ROW_OFFSET = 1;     // Offset from height to print footer text
    const int BOTTOM_BORDER_ROW_OFFSET = 3;   // Offset from height for the bottom border (height - 3)
    const int LINE_VERTICAL_OFFSET = 2;       // Height reduction for vertical lines (height - 2)
    const int LINE_HORIZONTAL_OFFSET = 2;     // Width reduction for horizontal lines (width - 2)
    // ----------------------------------------------------
                                        
    WINDOW *box_window;
    int choice = 0;
    int highlight = 0;
    int current_option;
    int continue_picking = 1;
    int width;
    int height;
    int top_option_index = 0;
    int max_visible_options;
    int option_index;
    int    options_count  = count_courses();
    int    row;
    course *p_courses       = get_courses();
    char   **menu_options = courses_to_strings(p_courses, options_count);

    if (COLS > PREFERRED_MENU_WIDTH && LINES > PREFERRED_MENU_HEIGHT)
    {
       height = PREFERRED_MENU_HEIGHT;
       width  = PREFERRED_MENU_WIDTH;
    }
    else
    {
       height = LINES;
       width  = COLS;
    }   

    // Calculate the maximum number of options that can fit in the menu area
    max_visible_options = height - MENU_START_ROW - BOTTOM_BORDER_ROW_OFFSET;

    box_window = newwin(height, width, 0, 0);
    keypad(box_window, TRUE);
    init_pair(TITLE_COLOR_PAIR, COLOR_YELLOW, COLOR_BLACK);
    init_pair(HEADER_COLOR_PAIR, COLOR_BLUE, COLOR_BLACK);

    do
    {
       werase(box_window);
       
       /* Horizontal Lines (and the box itself) */
       mvwhline (box_window, TOP_BORDER_ROW,                    0,                  ACS_HLINE, width);
       wattron  (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
       mvwprintw(box_window, TITLE_ROW,                         TITLE_LEFT_PADDING, "%s",      "MANAGE COURSES");
       wattroff (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
       mvwhline (box_window, MENU_SEPARATOR_ROW,                1,                  ACS_HLINE, width - MENU_LEFT_PADDING);
       mvwhline (box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,                  ACS_HLINE, width);

       /* Vertical Lines */
       mvwvline (box_window, TOP_BORDER_ROW, 0,         ACS_VLINE, height - LINE_VERTICAL_OFFSET);
       mvwvline (box_window, TOP_BORDER_ROW, width - 1, ACS_VLINE, height - LINE_VERTICAL_OFFSET);

       /* Corners */
       mvwaddch(box_window, TOP_BORDER_ROW,                    0,         ACS_ULCORNER);
       mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,         ACS_LLCORNER);
       mvwaddch(box_window, TOP_BORDER_ROW,                    width - 1, ACS_URCORNER);
       mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, width - 1, ACS_LRCORNER);

       wattron  (box_window, COLOR_PAIR(HEADER_COLOR_PAIR));
       mvwprintw(box_window, MENU_HEADERS_START, MENU_LEFT_PADDING, "NAME                           NUMBER     INSTRUCTOR             GRADE"); 
       wattroff (box_window, COLOR_PAIR(HEADER_COLOR_PAIR));

       mvwprintw(box_window, height - FOOTER_TEXT_ROW_OFFSET, MENU_LEFT_PADDING, "New: N    Edit: E    Manage: Enter    Delete: D    Quit: Q");


       for (current_option = 0; 
            current_option < max_visible_options && (top_option_index + current_option) < options_count; 
            current_option++)
       {
           option_index = top_option_index + current_option;
           
           row = MENU_START_ROW + current_option; 
           
           /* Highlight the currently selected option */
           if (option_index == highlight)
           {
             wattron  (box_window, A_REVERSE);
             mvwprintw(box_window, row, MENU_LEFT_PADDING, menu_options[option_index]);
             wattroff (box_window, A_REVERSE);
           }
           else
           {
             mvwprintw(box_window, row, MENU_LEFT_PADDING, menu_options[option_index]);
           }
       }
       
       wrefresh(box_window); 
       choice = wgetch(box_window);

       switch(toupper(choice))
       {
          case '\n':
            create_assignment_menu(&p_courses[highlight]);
            break;
          case KEY_UP:
             if (highlight > 0)
             {
                highlight--;
                if (highlight < top_option_index) {
                   top_option_index--;
                }
             }
             break;
          case KEY_DOWN:
             if (highlight < options_count - 1)
             {
                highlight++;
                if (highlight >= top_option_index + max_visible_options) {
                   top_option_index++;
                }
             }
             break;
          case 'N':
             m_create_course(); //$
             break;
          case 'E':
             m_edit_course(highlight); //$
             break;
          case 'D':
             free_strings(menu_options, options_count);
             delete_course(p_courses, &options_count, highlight);
             save_courses(p_courses, options_count);
             menu_options = courses_to_strings(p_courses, options_count);
             break;
          case 'Q':
             continue_picking = 0;
             break; 
          default:
             choice = 0;
             break;
       }
    } while (continue_picking);

    delwin(box_window);
    curs_set(1);
    return choice;
}

int create_assignment_menu (course *p_course)
{
    // --- Layout Constants (Replaces hardcoded numbers) ---
    const int TOP_BORDER_ROW = 0;             // Row for the top border
    const int TITLE_ROW = 2;                  // Row for the title
    const int TITLE_LEFT_PADDING = 32;         // Column for the title
    const int MENU_SEPARATOR_ROW = 4;         // Row for the separator line below the title
    const int MENU_START_ROW = MENU_SEPARATOR_ROW + 2; // Row where the first menu item starts (5)
    const int MENU_HEADERS_START = MENU_SEPARATOR_ROW + 1;
    const int MENU_LEFT_PADDING = 2;          // Column for the menu items
    const int FOOTER_TEXT_ROW_OFFSET = 1;     // Offset from height to print footer text
    const int BOTTOM_BORDER_ROW_OFFSET = 3;   // Offset from height for the bottom border (height - 3)
    const int LINE_VERTICAL_OFFSET = 2;       // Height reduction for vertical lines (height - 2)
    const int LINE_HORIZONTAL_OFFSET = 2;     // Width reduction for horizontal lines (width - 2)
    // ----------------------------------------------------
                                        
    WINDOW *box_window;
    int choice = 0;
    int highlight = 0;
    int current_option;
    int continue_picking = 1;
    int width;
    int height;
    int top_option_index = 0;
    int max_visible_options;
    int option_index;
    int    options_count  = count_assignments(p_course->file_name);
    int    row;
    assignment *p_assignments = get_file_assignments(p_course->file_name);
    getch();
    char   **menu_options     = assignments_to_strings(p_assignments, options_count, p_course->file_name);
    float grade;

    if (COLS > PREFERRED_MENU_WIDTH && LINES > PREFERRED_MENU_HEIGHT)
    {
       height = PREFERRED_MENU_HEIGHT;
       width  = PREFERRED_MENU_WIDTH;
    }
    else
    {
       height = LINES;
       width  = COLS;
    }   

    // Calculate the maximum number of options that can fit in the menu area
    max_visible_options = height - MENU_START_ROW - BOTTOM_BORDER_ROW_OFFSET;

    box_window = newwin(height, width, 0, 0);
    keypad(box_window, TRUE);
    init_pair(TITLE_COLOR_PAIR, COLOR_YELLOW,  COLOR_BLACK);
    init_pair(HEADER_COLOR_PAIR, COLOR_BLUE,   COLOR_BLACK);
    //$
    init_pair(GREEN_COLOR_PAIR,  COLOR_GREEN,  COLOR_BLACK);
    init_pair(BLUE_COLOR_PAIR,   COLOR_BLUE,   COLOR_BLACK);
    init_pair(YELLOW_COLOR_PAIR, COLOR_YELLOW, COLOR_BLACK);
    init_pair(RED_COLOR_PAIR,     COLOR_RED,   COLOR_BLACK);
    //$


    do
    {
       werase(box_window);
       
       /* Horizontal Lines (and the box itself) */
       mvwhline (box_window, TOP_BORDER_ROW,                    0,                  ACS_HLINE, width);
       wattron  (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
       mvwprintw(box_window, TITLE_ROW,                         TITLE_LEFT_PADDING, "%s",      "MANAGE ASSIGNMENTS");
       wattroff (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
       mvwhline (box_window, MENU_SEPARATOR_ROW,                1,                  ACS_HLINE, width - MENU_LEFT_PADDING);
       mvwhline (box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,                  ACS_HLINE, width);

       /* Vertical Lines */
       mvwvline (box_window, TOP_BORDER_ROW, 0,         ACS_VLINE, height - LINE_VERTICAL_OFFSET);
       mvwvline (box_window, TOP_BORDER_ROW, width - 1, ACS_VLINE, height - LINE_VERTICAL_OFFSET);

       /* Corners */
       mvwaddch(box_window, TOP_BORDER_ROW,                    0,         ACS_ULCORNER);
       mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,         ACS_LLCORNER);
       mvwaddch(box_window, TOP_BORDER_ROW,                    width - 1, ACS_URCORNER);
       mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, width - 1, ACS_LRCORNER);

       wattron  (box_window, COLOR_PAIR(HEADER_COLOR_PAIR));
       mvwprintw(box_window, MENU_HEADERS_START, MENU_LEFT_PADDING, "DATE  NAME                             GRADE                 COMPLETED"); //Date  | Name                           | Grade                   | Completed
       wattroff (box_window, COLOR_PAIR(HEADER_COLOR_PAIR));

       mvwprintw(box_window, height - FOOTER_TEXT_ROW_OFFSET, MENU_LEFT_PADDING, "New: N    Edit: ENTER    Delete: D    Quit: Q");


       for (current_option = 0; 
            current_option < max_visible_options && (top_option_index + current_option) < options_count; 
            current_option++)
       {
            option_index = top_option_index + current_option;
           
            row = MENU_START_ROW + current_option; 

            /* Set the color of the string based on an assignment grade       */
            grade = p_assignments[option_index].earned_points / p_assignments[option_index].total_points;
            if ((grade * 100.0f) >= 90.0f) /* A */
               wattron(box_window, COLOR_PAIR(GREEN_COLOR_PAIR)); //$
            else
            if ((grade * 100.0f) >= 80.0f) /* B */
               wattron(box_window, COLOR_PAIR(BLUE_COLOR_PAIR));
            else
            if ((grade * 100.0f) >= 70.0f); /* C */
            else
            if ((grade * 100.0f) >= 60.0f) /* D */
               wattron(box_window, COLOR_PAIR(YELLOW_COLOR_PAIR));
            else
               wattron(box_window, COLOR_PAIR(RED_COLOR_PAIR));
               
           /* Highlight the currently selected option */
           if (option_index == highlight)
           {
             wattron  (box_window, A_REVERSE);
             mvwprintw(box_window, row, MENU_LEFT_PADDING, menu_options[option_index]);
             wattroff (box_window, A_REVERSE);
           }
           else
           {
             mvwprintw(box_window, row, MENU_LEFT_PADDING, menu_options[option_index]);
           }
           //$ wattroff
           //$ IF-ELSE like above
           /* Stop coloring assignments by grade                              */
           if ((grade * 100.0f) >= 90.0f) /* A */
              wattroff(box_window, COLOR_PAIR(GREEN_COLOR_PAIR)); //$
           else
           if ((grade * 100.0f) >= 80.0f) /* B */
              wattroff(box_window, COLOR_PAIR(BLUE_COLOR_PAIR));
           else
           if ((grade * 100.0f) >= 70.0f); /* C */
           else
           if ((grade * 100.0f) >= 60.0f) /* D */
              wattroff(box_window, COLOR_PAIR(YELLOW_COLOR_PAIR));
           else
              wattroff(box_window, COLOR_PAIR(RED_COLOR_PAIR));
       }
       
       wrefresh(box_window); 
       choice = wgetch(box_window);

       switch(toupper(choice))
       {
          case '\n':
             break;
          case KEY_UP:
             if (highlight > 0)
             {
                highlight--;
                if (highlight < top_option_index) {
                   top_option_index--;
                }
             }
             break;
          case KEY_DOWN:
             if (highlight < options_count - 1)
             {
                highlight++;
                if (highlight >= top_option_index + max_visible_options) {
                   top_option_index++;
                }
             }
             break;
          case 'N':
             break;
          case 'D':
             free_strings(menu_options, options_count);
             delete_assignment(p_course->file_name, p_assignments[highlight].name);
             p_assignments = get_file_assignments(p_course->file_name);
getch();
             menu_options = assignments_to_strings(p_assignments, options_count - 1, p_course->file_name);
             break;
          case 'Q':
             continue_picking = 0;
             break; 
          default:
             choice = 0;
             break;
       }
    } while (continue_picking);

    delwin(box_window);
    curs_set(1);
    return choice;
}

/* Uses promts to create a new course and produces the finished course */
void m_create_course()
{
   const int TOP_BORDER_ROW = 0;             // Row for the top border
   const int TITLE_ROW = 2;                  // Row for the title
   const int TITLE_LEFT_PADDING = 32;         // Column for the title
   const int MENU_SEPARATOR_ROW = 4;         // Row for the separator line below the title
   const int MENU_START_ROW = MENU_SEPARATOR_ROW + 2; // Row where the first menu item starts (5)
   const int MENU_HEADERS_START = MENU_SEPARATOR_ROW + 1;
   const int MENU_LEFT_PADDING = 2;          // Column for the menu items
   const int FOOTER_TEXT_ROW_OFFSET = 1;     // Offset from height to print footer text
   const int BOTTOM_BORDER_ROW_OFFSET = 3;   // Offset from height for the bottom border (height - 3)
   const int LINE_VERTICAL_OFFSET = 2;       // Height reduction for vertical lines (height - 2)

   WINDOW *box_window;
   int choice = 0;
   int highlight = 0;
   int current_option;
   int continue_picking = 1;
   int width;
   int height;
   int top_option_index = 0;
   int max_visible_options;
   int option_index;
   int    options_count  = count_courses();
   int    row;
   course *p_courses       = get_courses();
   char   **menu_options = courses_to_strings(p_courses, options_count);

   course new_course;
   char   confirm_save;
   int    course_count,
          input_valid;

   if (COLS > PREFERRED_MENU_WIDTH && LINES > PREFERRED_MENU_HEIGHT)
   {
      height = PREFERRED_MENU_HEIGHT;
      width  = PREFERRED_MENU_WIDTH;
   }
   else
   {
      height = LINES;
      width  = COLS;
   }

   box_window = newwin(height, width, 0, 0);
   keypad(box_window, TRUE);

   werase(box_window);
      
   /* Horizontal Lines (and the box itself) */
   mvwhline (box_window, TOP_BORDER_ROW,                    0,                  ACS_HLINE, width);
   wattron  (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwprintw(box_window, TITLE_ROW,                         TITLE_LEFT_PADDING, "%s",      "CREATE COURSE");
   wattroff (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwhline (box_window, MENU_SEPARATOR_ROW,                1,                  ACS_HLINE, width - MENU_LEFT_PADDING);
   mvwhline (box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,                  ACS_HLINE, width);

   /* Vertical Lines */
   mvwvline (box_window, TOP_BORDER_ROW, 0,         ACS_VLINE, height - LINE_VERTICAL_OFFSET);
   mvwvline (box_window, TOP_BORDER_ROW, width - 1, ACS_VLINE, height - LINE_VERTICAL_OFFSET);

   /* Corners */
   mvwaddch(box_window, TOP_BORDER_ROW,                    0,         ACS_ULCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,         ACS_LLCORNER);
   mvwaddch(box_window, TOP_BORDER_ROW,                    width - 1, ACS_URCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, width - 1, ACS_LRCORNER);

   mvwprintw(box_window, MENU_SEPARATOR_ROW + 2, MENU_LEFT_PADDING, "Course Name:   ");
   mvwprintw(box_window, MENU_SEPARATOR_ROW + 4, MENU_LEFT_PADDING, "Instructor:    ");
   mvwprintw(box_window, MENU_SEPARATOR_ROW + 6, MENU_LEFT_PADDING, "Course Number: ");
   
   wrefresh(box_window);
   
   strncpy(new_course.course_name,   get_user_string(sizeof(new_course.course_name),   MENU_SEPARATOR_ROW + 2, MENU_LEFT_PADDING + 15), sizeof(new_course.course_name));
   strncpy(new_course.instructor,    get_user_string(sizeof(new_course.instructor),    MENU_SEPARATOR_ROW + 4, MENU_LEFT_PADDING + 15), sizeof(new_course.instructor));
   strncpy(new_course.course_number, get_user_string(sizeof(new_course.course_number), MENU_SEPARATOR_ROW + 6, MENU_LEFT_PADDING + 15), sizeof(new_course.course_number));

   /* Assign file name */
   sprintf(new_course.file_name, "save-files/%s-assignments.bin", new_course.course_name);
   replace_spaces(new_course.file_name, '_');

   werase(box_window);
   
   /* Horizontal Lines (and the box itself) */
   mvwhline (box_window, TOP_BORDER_ROW,                    0,                  ACS_HLINE, width);
   wattron  (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwprintw(box_window, TITLE_ROW,                         TITLE_LEFT_PADDING, "%s",      "CREATE COURSE");
   wattroff (box_window, COLOR_PAIR(TITLE_COLOR_PAIR));
   mvwhline (box_window, MENU_SEPARATOR_ROW,                1,                  ACS_HLINE, width - MENU_LEFT_PADDING);
   mvwhline (box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,                  ACS_HLINE, width);
   
   /* Vertical Lines */
   mvwvline (box_window, TOP_BORDER_ROW, 0,         ACS_VLINE, height - LINE_VERTICAL_OFFSET);
   mvwvline (box_window, TOP_BORDER_ROW, width - 1, ACS_VLINE, height - LINE_VERTICAL_OFFSET);
   
   /* Corners */
   mvwaddch(box_window, TOP_BORDER_ROW,                    0,         ACS_ULCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, 0,         ACS_LLCORNER);
   mvwaddch(box_window, TOP_BORDER_ROW,                    width - 1, ACS_URCORNER);
   mvwaddch(box_window, height - BOTTOM_BORDER_ROW_OFFSET, width - 1, ACS_LRCORNER);
   
   mvwprintw(box_window, MENU_SEPARATOR_ROW + 2, MENU_LEFT_PADDING, "Do you want to save this course to your courses list? (Y/N): ");
   
   wrefresh(box_window);

   noecho();
   do
   {
      choice = wgetch(box_window);
   } while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N');
   echo();

   
   
   /* Save or discard depending on user selection */
   if (choice == 'y' || choice == 'Y' )
   {
      p_courses    = get_courses();
      course_count = count_courses();
      p_courses    = realloc(p_courses, (course_count + 1) * sizeof(course));
      
      p_courses[course_count] = new_course;
      course_count++;

      save_courses(p_courses, course_count);
   }
}