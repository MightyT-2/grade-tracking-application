#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
//#include <menu.h>
#include <ncursesw/curses.h>
#include "gtlib.h"

/* Get a date from the user */
date curses_get_date(WINDOW *wind, int ycord, int xcord, char *prompt)
{
    /* This will only take in valid dates according to the mm/dd format. As such */
    /* the logic behind this is complicated. The main loop can be divided into two */
    /* parts: input and display. The only 3 valid forms of input (besides the enter */
    /* key at the end of input)*/
    date new_date = {0, 0};             /*  */
    char keycode[4],                    /*  */
         date_string[6] = "\0",         /*  */
         *cur_char = prompt;            /*  */
    int  user_input = 0,                /*  */
         digit_count = 0,               /*  */
         prompt_len = 0;                /*  */
    bool is_day = FALSE,                /*  */
         is_single_digit_month = FALSE, /*  */
         is_single_digit_day = FALSE,   /*  */
         show_slash = FALSE;            /*  */

    /* Print the prompt */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /*  */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + digit_count)) != '\n' || new_date.month == 0 || new_date.day == 0)
    {

        /* Handle digit input */
        if (user_input >= 48 && user_input <= 57)
        {

            /* Add to the month */
            if (((is_single_digit_month && new_date.month == 0) ||
                 (!is_single_digit_month && new_date.month < 2)) &&
                !(!is_single_digit_month && new_date.month == 1 && user_input > 50) &&
                !show_slash)
            {
                new_date.month *= 10;
                new_date.month += (int)(user_input - 48);
                if (user_input == '0' && new_date.month == 0)
                {
                    is_single_digit_month = TRUE;
                }
            }

            /* Add to the day */
            else if ((is_single_digit_day && new_date.day == 0) ||  // single digit is specified, only add if day is 0
                    (!is_single_digit_day && new_date.day < 3) ||  // single digit is not specified and day is less than 3, add
                    (!is_single_digit_day && new_date.day == 3 &&  // single digit is not specified and day is 3 and
                     (new_date.day != 2 && user_input == '0' ||  //   if month is not february, if input is 0 or
                      (user_input == '1' && (new_date.month == 1 ||  // input is 1 and month is January or
                                             new_date.month == 3 ||  //                         March or
                                             new_date.month == 5 ||  //                         May or
                                             new_date.month == 7 ||  //                         July or
                                             new_date.month == 8 ||  //                         August or
                                             new_date.month == 10 ||  //                        October or
                                             new_date.month == 12))))) //                       December
            {
                new_date.day *= 10;
                new_date.day += (int)(user_input - 48);
                if (user_input == '0' && new_date.day == 0)
                {
                    is_single_digit_day = TRUE;
                }
            }
        }

        /* Handle backslash input */
        if (user_input == '/')
        {
            if (new_date.month > 0 && new_date.day == 0 && !is_single_digit_day)
               show_slash = TRUE;
        }

        /* User hits backspace */
        if (user_input == 127)
        {

            /* Remove from day */
            if ((is_single_digit_day && new_date.day == 0) ||
                (new_date.day > 0))
            {
                if (new_date.day == 0)
                {
                    is_single_digit_day = FALSE;
                }
                new_date.day -= new_date.day % 10;
                new_date.day /= 10;
            }

            /* Turn off slash */
            else if (show_slash)
            {
                show_slash = FALSE;
            }

            /* Remove from month */
            else if ((is_single_digit_month && new_date.month == 0) ||
                     (new_date.month > 0))
            {
                if (new_date.month == 0)
                {
                    is_single_digit_month = FALSE;
                }
                new_date.month -= new_date.month % 10;
                new_date.month /= 10;
            }
        }
        
        /* Print 5 digits */
        if ((is_single_digit_day && new_date.day > 0) ||
            (new_date.day > 3 || (new_date.day > 2 && new_date.month == 2)))
        {
            digit_count = 5;
            sprintf(date_string, "%02d/%02d", new_date.month, new_date.day);
        }
        /* Print 4 digits */
        else if ((is_single_digit_day && new_date.day == 0) ||
                 ((!is_single_digit_day && new_date.day > 0)))
        {
            digit_count = 4;
            sprintf(date_string, "%02d/%1d ", new_date.month, new_date.day);
        }
        /* Print 3 digits */
        else if (new_date.day == 0 && !is_single_digit_day && show_slash)
        {
            digit_count = 3;
            sprintf(date_string, "%02d/  ", new_date.month);
        }
        /* Print 2 digits */
        else if ((is_single_digit_month && new_date.month > 0) ||
                 (!is_single_digit_month && new_date.month > 1))
        {
            digit_count = 2;
            sprintf(date_string, "%02d   ", new_date.month);
        }
        /* Print 1 digit */
        else if ((is_single_digit_month && new_date.month == 0) ||
                 (!is_single_digit_month && new_date.month == 1))
        {
            digit_count = 1;
            sprintf(date_string, "%1d    ", new_date.month);
        }
        /* Print 0 digits*/
        else
        {
            digit_count = 0;
            sprintf(date_string, "     ");
        }
        mvwaddstr(wind, ycord, xcord + prompt_len, date_string);
        wrefresh(wind);
    }
    
    sprintf(date_string, "%02d/%02d", new_date.month, new_date.day);
    mvwaddstr(wind, ycord, xcord + prompt_len, date_string);
    
    return new_date;
    
}

/* Get a date from the user */
void curses_edit_date(WINDOW *wind, int ycord, int xcord, char *prompt, date *edit_date)
{
    /* This will only take in valid dates according to the mm/dd format. As such */
    /* the logic behind this is complicated. The main loop can be divided into two */
    /* parts: input and display. The only 3 valid forms of input (besides the enter */
    /* key at the end of input)*/
    char keycode[4],                    /*  */
         date_string[6] = "\0",         /*  */
         *cur_char = prompt;            /*  */
    int  user_input = 0,                /*  */
         digit_count = 0,               /*  */
         prompt_len = 0;                /*  */
    bool is_day = FALSE,                /*  */
         is_single_digit_month = FALSE, /*  */
         is_single_digit_day = FALSE,   /*  */
         show_slash = FALSE;            /*  */

    /* Print the prompt */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /* Print 5 digits */
    if ((is_single_digit_day && edit_date->day > 0) ||
        (edit_date->day > 3 || (edit_date->day > 2 && edit_date->month == 2)))
    {
        digit_count = 5;
        sprintf(date_string, "%02d/%02d", edit_date->month, edit_date->day);
    }
    /* Print 4 digits */
    else if ((is_single_digit_day && edit_date->day == 0) ||
                ((!is_single_digit_day && edit_date->day > 0)))
    {
        digit_count = 4;
        sprintf(date_string, "%02d/%1d ", edit_date->month, edit_date->day);
    }
    /* Print 3 digits */
    else if (edit_date->day == 0 && !is_single_digit_day && show_slash)
    {
        digit_count = 3;
        sprintf(date_string, "%02d/  ", edit_date->month);
    }
    /* Print 2 digits */
    else if ((is_single_digit_month && edit_date->month > 0) ||
                (!is_single_digit_month && edit_date->month > 1))
    {
        digit_count = 2;
        sprintf(date_string, "%02d   ", edit_date->month);
    }
    /* Print 1 digit */
    else if ((is_single_digit_month && edit_date->month == 0) ||
                (!is_single_digit_month && edit_date->month == 1))
    {
        digit_count = 1;
        sprintf(date_string, "%1d    ", edit_date->month);
    }
    /* Print 0 digits*/
    else
    {
        digit_count = 0;
        sprintf(date_string, "     ");
    }
    mvwaddstr(wind, ycord, xcord + prompt_len, date_string);
    
    /* Get user input */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + digit_count)) != '\n' || edit_date->month == 0 || edit_date->day == 0)
    {

        /* Handle digit input */
        if (user_input >= 48 && user_input <= 57)
        {

            /* Add to the month */
            if (((is_single_digit_month && edit_date->month == 0) ||
                 (!is_single_digit_month && edit_date->month < 2)) &&
                !(!is_single_digit_month && edit_date->month == 1 && user_input > 50) &&
                !show_slash)
            {
                edit_date->month *= 10;
                edit_date->month += (int)(user_input - 48);
                if (user_input == '0' && edit_date->month == 0)
                {
                    is_single_digit_month = TRUE;
                }
            }

            /* Add to the day */
            else if ((is_single_digit_day && edit_date->day == 0) ||  // single digit is specified, only add if day is 0
                    (!is_single_digit_day && edit_date->day < 3) ||  // single digit is not specified and day is less than 3, add
                    (!is_single_digit_day && edit_date->day == 3 &&  // single digit is not specified and day is 3 and
                     (edit_date->day != 2 && user_input == '0' ||  //   if month is not february, if input is 0 or
                      (user_input == '1' && (edit_date->month == 1 ||  // input is 1 and month is January or
                                             edit_date->month == 3 ||  //                         March or
                                             edit_date->month == 5 ||  //                         May or
                                             edit_date->month == 7 ||  //                         July or
                                             edit_date->month == 8 ||  //                         August or
                                             edit_date->month == 10 ||  //                        October or
                                             edit_date->month == 12))))) //                       December
            {
                edit_date->day *= 10;
                edit_date->day += (int)(user_input - 48);
                if (user_input == '0' && edit_date->day == 0)
                {
                    is_single_digit_day = TRUE;
                }
            }
        }

        /* Handle backslash input */
        if (user_input == '/')
        {
            if (edit_date->month > 0 && edit_date->day == 0 && !is_single_digit_day)
               show_slash = TRUE;
        }

        /* User hits backspace */
        if (user_input == 127)
        {

            /* Remove from day */
            if ((is_single_digit_day && edit_date->day == 0) ||
                (edit_date->day > 0))
            {
                if (edit_date->day == 0)
                {
                    is_single_digit_day = FALSE;
                }
                edit_date->day -= edit_date->day % 10;
                edit_date->day /= 10;
            }

            /* Turn off slash */
            else if (show_slash)
            {
                show_slash = FALSE;
            }

            /* Remove from month */
            else if ((is_single_digit_month && edit_date->month == 0) ||
                     (edit_date->month > 0))
            {
                if (edit_date->month == 0)
                {
                    is_single_digit_month = FALSE;
                }
                edit_date->month -= edit_date->month % 10;
                edit_date->month /= 10;
            }
        }
        
        /* Print 5 digits */
        if ((is_single_digit_day && edit_date->day > 0) ||
            (edit_date->day > 3 || (edit_date->day > 2 && edit_date->month == 2)))
        {
            digit_count = 5;
            sprintf(date_string, "%02d/%02d", edit_date->month, edit_date->day);
        }
        /* Print 4 digits */
        else if ((is_single_digit_day && edit_date->day == 0) ||
                 ((!is_single_digit_day && edit_date->day > 0)))
        {
            digit_count = 4;
            sprintf(date_string, "%02d/%1d ", edit_date->month, edit_date->day);
        }
        /* Print 3 digits */
        else if (edit_date->day == 0 && !is_single_digit_day && show_slash)
        {
            digit_count = 3;
            sprintf(date_string, "%02d/  ", edit_date->month);
        }
        /* Print 2 digits */
        else if ((is_single_digit_month && edit_date->month > 0) ||
                 (!is_single_digit_month && edit_date->month > 1))
        {
            digit_count = 2;
            sprintf(date_string, "%02d   ", edit_date->month);
        }
        /* Print 1 digit */
        else if ((is_single_digit_month && edit_date->month == 0) ||
                 (!is_single_digit_month && edit_date->month == 1))
        {
            digit_count = 1;
            sprintf(date_string, "%1d    ", edit_date->month);
        }
        /* Print 0 digits*/
        else
        {
            digit_count = 0;
            sprintf(date_string, "     ");
        }
        mvwaddstr(wind, ycord, xcord + prompt_len, date_string);
        wrefresh(wind);
    }
    
    sprintf(date_string, "%02d/%02d", edit_date->month, edit_date->day);
    mvwaddstr(wind, ycord, xcord + prompt_len, date_string);
    
    return;
    
}

/* Get a string from the user */
char *curses_get_string(WINDOW *wind, int ycord, int xcord, const char *prompt, int string_len)
{
    char *new_string,                /* Holds the string being received                          */
         *cur_char = (char *)prompt; /* Points to the last character in the string being handled */
         int  user_input = 0,             /* Holds user's last key press                              */
         prompt_len = 0;             /* Tracks length of the input prompt                        */
         
         /* Attempt to allocate memory for the new string */
         if ((new_string = (char *)malloc(string_len * sizeof(char))) == NULL)
         {
             printf("\n\nERROR: An error occurred in curses_get_string().");
             printf(  "\n       Unable to allocate memory for the string.");
             printf(  "\n       Program is aborting.");
             exit  (EXIT_FAILURE);
    }
    *new_string = '\0';
    
    /* Print the prompt */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /* Get user input */
    wrefresh(wind);
    cur_char = new_string;
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + (int)(cur_char - new_string))) != '\n')
    {

        /* Handle valid characters */
        if (user_input >= 32 && user_input <= 126 && (int)(cur_char - new_string) < string_len)
        {
            *cur_char = (char)user_input;
            *++cur_char = '\0';
        }

        /* Handle backspace */
        if (user_input == 127 && (int)(cur_char - new_string) > 0)
        {
            mvwaddch(wind, ycord, xcord + prompt_len + (int)(cur_char - new_string) - 1, ' ');
            *--cur_char = '\0';
        }

        /* Show user input progress */
        mvwaddstr(wind, ycord, xcord + prompt_len, new_string);
        wrefresh(wind);
    }
    
    /* Return string */
    return new_string;
}

/* Allow the user to edit a string */
void curses_edit_string(WINDOW *wind, int ycord, int xcord, const char *prompt, int string_len, char *edit_string)
{
    char *cur_char = (char *)prompt; /*  */
    int  user_input = 0,             /*  */
         prompt_len = 0;             /*  */

    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    cur_char = edit_string;
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + prompt_len + (int)(cur_char - edit_string), *cur_char);
        cur_char++;
    }
    mvwaddstr(wind, 20, 20, edit_string);
    
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + (int)(cur_char - edit_string))) != '\n')
    {
        if (user_input >= 32 && user_input <= 126 && (int)(cur_char - edit_string) < string_len)
        {
            *cur_char = (char)user_input;
            *++cur_char = '\0';
        }
        if (user_input == 127 && (int)(cur_char - edit_string) > 0)
        {
            mvwaddch(wind, ycord, xcord + prompt_len + (int)(cur_char - edit_string) - 1, ' ');
            *--cur_char = '\0';
        }
        mvwaddstr(wind, ycord, xcord + prompt_len, edit_string);
        wrefresh(wind);
    }

    return;
}

/* Get an integer from the user */ //32,767
int curses_get_int(WINDOW *wind, int ycord, int xcord, const char *prompt, int max_int, bool allow_zero)
{
    char *cur_char = (char *)prompt, /* Points to the last character in the string being handled */
         output[11];                 /* Holds the current new int and displays it to the user    */
    int  new_int = 0,                /* Holds the integer being received                         */
         user_input = 0,             /* Holds user's last key press                              */
         prompt_len = 0,             /* Tracks length of the input prompt                        */
         input_len = 0;              /* Length of the number being entered                       */
    char debug[11];

    // sprintf(debug, "%10d", someint);
    // mvwaddstr(wind, 11, 15, debug);
    // wrefresh(wind);
    
    /* Print the prompt */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /* Get user input */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + input_len)) != '\n' || (new_int == 0 && !allow_zero))
    {
        
        /* Handle valid digits */
        if (user_input >= 48 && user_input <= 57 && new_int < max_int)
        {
            new_int *= 10;
            new_int += user_input - 48;
            input_len++;
        }
        
        /* Handle backspace */
        if (user_input == 127 && new_int > 0)
        {
            new_int -= new_int % 10;
            new_int /= 10;
            input_len--;
        }

        if (new_int > max_int)
        {
            input_len = 0;
            for (new_int = max_int; new_int > 0; new_int /= 10)
            {
                input_len++;
            }
            new_int = max_int;
        }
        
        /* Show user input progress */
        mvwaddstr(wind, ycord, xcord + prompt_len, "      ");
        if (new_int > 0 || allow_zero)
        {
            sprintf(output, "%d", new_int);
            mvwaddstr(wind, ycord, xcord + prompt_len, output);
        }
        wrefresh(wind);
    }
    
    /* Return integer */
    return new_int;
}

/* Get an integer from the user */ //32,767
void curses_edit_int(WINDOW *wind, int ycord, int xcord, const char *prompt, int max_int, int *edit_int, bool allow_zero)
{
    char *cur_char = (char *)prompt, /* Points to the last character in the string being handled */
         output[11];                 /* Holds the current new int and displays it to the user    */
    int  user_input = 0,             /* Holds user's last key press                              */
         prompt_len = 0,             /* Tracks length of the input prompt                        */
         input_len = 0,              /* Length of the number being entered                       */
         digit_count;
    char debug[11];

    digit_count = *edit_int;
    while (digit_count > 0)
    {
        digit_count /= 10;
        input_len++;
    }

    /* Print the prompt */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
        
    /* Show user input progress */
    sprintf(output, "%d", *edit_int);
    mvwaddstr(wind, ycord, xcord + prompt_len, output);
    
    /* Get user input */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + input_len)) != '\n' || (*edit_int == 0 && !allow_zero))
    {
        
        /* Handle valid digits */
        if (user_input >= 48 && user_input <= 57 && *edit_int < max_int)
        {
            *edit_int *= 10;
            *edit_int += user_input - 48;
            input_len++;
        }
        
        /* Handle backspace */
        if (user_input == 127 && edit_int > 0)
        {
            *edit_int -= *edit_int % 10;
            *edit_int /= 10;
            input_len--;
            if (input_len < 0)
            {
                input_len = 0;
            }
        }
        
        if (*edit_int > max_int)
        {
            input_len = 0;
            for (*edit_int = max_int; *edit_int > 0; *edit_int /= 10)
            {
                input_len++;
            }
            *edit_int = max_int;
        }
        
        /* Show user input progress */
        mvwaddstr(wind, ycord, xcord + prompt_len, "      ");
        if (*edit_int > 0 || allow_zero)
        {
            sprintf(output, "%d", *edit_int);
            mvwaddstr(wind, ycord, xcord + prompt_len, output);
        }

        wrefresh(wind);
    }
    
    /* Return integer */
    return;
}

/* Get a float from the user */
float curses_get_float(WINDOW *wind, int ycord, int xcord, const char *prompt, float max_float, int max_decimal)
{

}

/* Get a float from the user */
void curses_edit_float(WINDOW *wind, int ycord, int xcord, const char *prompt, float max_float, int max_decimal, float *edit_float)
{

}

/* Gets the specifications for a new assignment from the user */
assignment curses_create_assignment(WINDOW *wind)
{
    assignment new_assignment;       /* The generated assignment to be returned */
    int        maxx = getmaxx(wind), /* Maximum window width */
    maxy = getmaxy(wind); /* Maximum window height */
    char debug[10];
    
    /* Prepare the window for the menu */
    wclear(wind);
    wborder(wind, ACS_VLINE,    ACS_VLINE,    ACS_HLINE,    ACS_HLINE,
        ACS_ULCORNER, ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
    mvwaddstr(wind, 2, 2, "Create New Assignment");

    /* Populate the values of the new assignment */
    new_assignment.id = curses_get_int(wind, 4, 2, "Enter the id number: ", 9999, FALSE);
    new_assignment.completion_date = curses_get_date(wind, 6, 2, "Enter the due date: ");
    strcpy(new_assignment.name, curses_get_string(wind, 8, 2, "Enter the name: ", 31));
    new_assignment.total_points = curses_get_int(wind, 10, 2, "Enter total points for the assignment: ", 100, FALSE);
    new_assignment.earned_points = curses_get_int(wind, 12, 2, "Enter earned points for the assignment: ", (int) new_assignment.total_points, TRUE);
    new_assignment.completed = curses_get_int(wind, 14, 2, "Is it completed (0 - no, 1 - yes): ", 1, TRUE);
    
    /* Return the assignment */
    return new_assignment;
}

/* Edits the specifications for an assignment from the user */
void curses_edit_assignment(WINDOW *wind, assignment *edit_assignment)
{
    char debug[10] = "here\0";
    
    
    curses_edit_int(wind, 4, 2, "ID number: ", 9999, &(edit_assignment->id), FALSE);
    // sprintf(debug, "%10d", );
    // mvwaddstr(wind, 11, 15, debug);
    // wrefresh(wind);
    curses_edit_date(wind, 6, 2, "Due date: ", &(edit_assignment->completion_date));
    curses_edit_string(wind, 8, 2, "Name: ", 31, edit_assignment->name);
    // curses_edit_int(wind, 10, 2, "Total points for the assignment: ", 100, &(edit_assignment->total_points), FALSE);
    // curses_edit_int(wind, 12, 2, "Earned points for the assignment: ", 100, &(edit_assignment->earned_points), TRUE);
    edit_assignment->completed = curses_get_int(wind, 14, 2, "Is it completed (0 - no, 1 - yes): ", 1, TRUE);

    return;
}

/* Gets the specifications for a new course from the user */
course curses_create_course()
{

}

/* Edits the specifications for a course from the user*/
void curses_edit_course()
{
    
}