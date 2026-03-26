#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <ncursesw/curses.h>
#include <math.h>
#include "gtlib.h"

/******************************************************************************/
/*                          Get a date from the user                          */
/******************************************************************************/
date curses_get_date(WINDOW *wind, int ycord, int xcord, char *prompt)
{
    /* This will only take in valid dates according to the mm/dd format. As such */
    /* the logic behind this is complicated. The main loop can be divided into two */
    /* parts: input and display. The only 3 valid forms of input (besides the enter */
    /* key at the end of input)*/
    date new_date = {0, 0};             /* The new date being constructed     */
    char date_string[6] = "\0",         /* The string to hold the date        */
         *cur_char = prompt;            /* Pointer to the current character   */
    int  user_input = 0,                /* The user's input                   */
         digit_count = 0,               /* The number of digits entered       */
         prompt_len = 0;                /* The length of the prompt           */
    bool is_single_digit_month = FALSE, /* Flag for single-digit month        */
         is_single_digit_day = FALSE,   /* Flag for single-digit day          */
         show_slash = FALSE;            /* Flag for showing the slash         */

    /* Print the prompt                                                       */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /* Get user input                                                         */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + digit_count)) != '\n' || new_date.month == 0 || new_date.day == 0)
    {

        /* Handle digit input                                                  */
        if (user_input >= 48 && user_input <= 57)
        {

            /* Add to the month                                                */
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

            /* Add to the day                                                  */
            else if ((is_single_digit_day && new_date.day == 0) ||     /* single digit is specified, only add if day is 0           */
                    (!is_single_digit_day && new_date.day < 3) ||      /* single digit is not specified and day is less than 3, add */
                    (!is_single_digit_day && new_date.day == 3 &&      /*single digit is not specified and day is 3 and             */
                     ((new_date.day != 2 && user_input == '0') ||      /*   if month is not february, if input is 0 or              */
                      (user_input == '1' && (new_date.month == 1 ||    /* input is 1 and month is January or                        */
                                             new_date.month == 3 ||    /*                         March or                          */
                                             new_date.month == 5 ||    /*                         May or                            */
                                             new_date.month == 7 ||    /*                         July or                           */
                                             new_date.month == 8 ||    /*                         August or                         */
                                             new_date.month == 10 ||   /*                         October or                        */
                                             new_date.month == 12))))) /*                         December                          */
            {
                new_date.day *= 10;
                new_date.day += (int)(user_input - 48);
                if (user_input == '0' && new_date.day == 0)
                {
                    is_single_digit_day = TRUE;
                }
            }
        }

        /* Handle backslash input                                             */
        if (user_input == '/')
        {
            if (new_date.month > 0 && new_date.day == 0 && !is_single_digit_day)
               show_slash = TRUE;
        }

        /* User hits backspace                                                */
        if (user_input == 127 || user_input == KEY_BACKSPACE || user_input == 8)
        {

            /* Remove from day                                                */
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

            /* Turn off slash                                                 */
            else if (show_slash)
            {
                show_slash = FALSE;
            }

            /* Remove from month                                              */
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
        
        /* Print 5 digits                                                     */
        if ((is_single_digit_day && new_date.day > 0) ||
            (new_date.day > 3 || (new_date.day > 2 && new_date.month == 2)))
        {
            digit_count = 5;
            sprintf(date_string, "%02d/%02d", new_date.month, new_date.day);
        }
        /* Print 4 digits                                                     */
        else if ((is_single_digit_day && new_date.day == 0) ||
                 ((!is_single_digit_day && new_date.day > 0)))
        {
            digit_count = 4;
            sprintf(date_string, "%02d/%1d ", new_date.month, new_date.day);
        }
        /* Print 3 digits                                                     */
        else if (new_date.day == 0 && !is_single_digit_day && show_slash)
        {
            digit_count = 3;
            sprintf(date_string, "%02d/  ", new_date.month);
        }
        /* Print 2 digits                                                     */
        else if ((is_single_digit_month && new_date.month > 0) ||
                 (!is_single_digit_month && new_date.month > 1))
        {
            digit_count = 2;
            sprintf(date_string, "%02d   ", new_date.month);
        }
        /* Print 1 digit                                                      */
        else if ((is_single_digit_month && new_date.month == 0) ||
                 (!is_single_digit_month && new_date.month == 1))
        {
            digit_count = 1;
            sprintf(date_string, "%1d    ", new_date.month);
        }
        /* Print 0 digits                                                     */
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

/******************************************************************************/
/*                           Edit the previous date                           */
/******************************************************************************/
void curses_edit_date(WINDOW *wind, int ycord, int xcord, char *prompt, date *edit_date)
{
    /* This will only take in valid dates according to the mm/dd format. As such */
    /* the logic behind this is complicated. The main loop can be divided into two */
    /* parts: input and display. The only 3 valid forms of input (besides the enter */
    /* key at the end of input)*/
    char date_string[6] = "\0",         /* The date string                    */
         *cur_char = prompt;            /* Pointer to the current character   */
                                        /*    in the prompt                   */
    int  user_input = 0,                /* The user's input                   */
         digit_count = 0,               /* The number of digits in the        */
                                        /*    date string                     */
         prompt_len = 0;                /* The length of the prompt           */
    bool is_single_digit_month = FALSE, /* Flag indicating if the month is    */
                                        /*    a single digit                  */
         is_single_digit_day = FALSE,   /* Flag indicating if the day is      */
                                        /*    a single digit                  */
         show_slash = FALSE;            /* Flag indicating if the slash       */
                                        /*    should be shown                 */

    /* Print the prompt                                                       */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /* Print 5 digits                                                         */
    if ((is_single_digit_day && edit_date->day > 0) ||
        (edit_date->day > 3 || (edit_date->day > 2 && edit_date->month == 2)))
    {
        digit_count = 5;
        sprintf(date_string, "%02d/%02d", edit_date->month, edit_date->day);
    }
    /* Print 4 digits                                                         */
    else if ((is_single_digit_day && edit_date->day == 0) ||
                ((!is_single_digit_day && edit_date->day > 0)))
    {
        digit_count = 4;
        sprintf(date_string, "%02d/%1d ", edit_date->month, edit_date->day);
    }
    /* Print 3 digits                                                         */
    else if (edit_date->day == 0 && !is_single_digit_day && show_slash)
    {
        digit_count = 3;
        sprintf(date_string, "%02d/  ", edit_date->month);
    }
    /* Print 2 digits                                                         */
    else if ((is_single_digit_month && edit_date->month > 0) ||
                (!is_single_digit_month && edit_date->month > 1))
    {
        digit_count = 2;
        sprintf(date_string, "%02d   ", edit_date->month);
    }
    /* Print 1 digit                                                          */
    else if ((is_single_digit_month && edit_date->month == 0) ||
                (!is_single_digit_month && edit_date->month == 1))
    {
        digit_count = 1;
        sprintf(date_string, "%1d    ", edit_date->month);
    }
    /* Print 0 digits                                                         */
    else
    {
        digit_count = 0;
        sprintf(date_string, "     ");
    }
    mvwaddstr(wind, ycord, xcord + prompt_len, date_string);
    
    /* Get user input                                                         */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + digit_count)) != '\n' || edit_date->month == 0 || edit_date->day == 0)
    {

        /* Handle digit input                                                 */
        if (user_input >= 48 && user_input <= 57)
        {

            /* Add to the month                                               */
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

            /* Add to the day                                                 */
            else if ((is_single_digit_day && edit_date->day == 0) ||     /* single digit is specified, only add if day is 0           */
                    (!is_single_digit_day && edit_date->day < 3) ||      /* single digit is not specified and day is less than 3, add */
                    (!is_single_digit_day && edit_date->day == 3 &&      /* single digit is not specified and day is 3 and            */
                     ((edit_date->day != 2 && user_input == '0') ||      /*   if month is not february, if input is 0 or              */
                      (user_input == '1' && (edit_date->month == 1 ||    /* input is 1 and month is January or                        */
                                             edit_date->month == 3 ||    /*                         March or                          */
                                             edit_date->month == 5 ||    /*                         May or                            */
                                             edit_date->month == 7 ||    /*                         July or                           */
                                             edit_date->month == 8 ||    /*                         August or                         */
                                             edit_date->month == 10 ||   /*                         October or                        */
                                             edit_date->month == 12))))) /*                         December                          */
            {
                edit_date->day *= 10;
                edit_date->day += (int)(user_input - 48);
                if (user_input == '0' && edit_date->day == 0)
                {
                    is_single_digit_day = TRUE;
                }
            }
        }

        /* Handle backslash input                                             */
        if (user_input == '/')
        {
            if (edit_date->month > 0 && edit_date->day == 0 && !is_single_digit_day)
               show_slash = TRUE;
        }

        /* User hits backspace                                                */
        if (user_input == 127 || user_input == KEY_BACKSPACE || user_input == 8)
        {

            /* Remove from day                                                */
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

            /* Turn off slash                                                 */
            else if (show_slash)
            {
                show_slash = FALSE;
            }

            /* Remove from month                                              */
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
        
        /* Print 5 digits                                                     */
        if ((is_single_digit_day && edit_date->day > 0) ||
            (edit_date->day > 3 || (edit_date->day > 2 && edit_date->month == 2)))
        {
            digit_count = 5;
            sprintf(date_string, "%02d/%02d", edit_date->month, edit_date->day);
        }
        /* Print 4 digits                                                     */
        else if ((is_single_digit_day && edit_date->day == 0) ||
                 ((!is_single_digit_day && edit_date->day > 0)))
        {
            digit_count = 4;
            sprintf(date_string, "%02d/%1d ", edit_date->month, edit_date->day);
        }
        /* Print 3 digits                                                     */
        else if (edit_date->day == 0 && !is_single_digit_day && show_slash)
        {
            digit_count = 3;
            sprintf(date_string, "%02d/  ", edit_date->month);
        }
        /* Print 2 digits                                                     */
        else if ((is_single_digit_month && edit_date->month > 0) ||
                 (!is_single_digit_month && edit_date->month > 1))
        {
            digit_count = 2;
            sprintf(date_string, "%02d   ", edit_date->month);
        }
        /* Print 1 digit                                                      */
        else if ((is_single_digit_month && edit_date->month == 0) ||
                 (!is_single_digit_month && edit_date->month == 1))
        {
            digit_count = 1;
            sprintf(date_string, "%1d    ", edit_date->month);
        }
        /* Print 0 digits                                                     */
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

/******************************************************************************/
/*                         Get a string from the user                         */
/******************************************************************************/
char *curses_get_string(WINDOW *wind, int ycord, int xcord, const char *prompt, int string_len)
{
    char *new_string,                /* Holds the string being received       */
         *cur_char = (char *)prompt; /* Points to the last character in the   */
                                     /*    string being handled               */
         int  user_input = 0,        /* Holds user's last key press           */
         prompt_len = 0;             /* Tracks length of the input prompt     */
         
         /* Attempt to allocate memory for the new string                     */
         if ((new_string = (char *)malloc(string_len * sizeof(char))) == NULL)
         {
             printf("\n\nERROR: An error occurred in curses_get_string().");
             printf(  "\n       Unable to allocate memory for the string.");
             printf(  "\n       Program is aborting.");
             exit  (EXIT_FAILURE);
    }
    *new_string = '\0';
    
    /* Print the prompt                                                       */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /* Get user input                                                          */
    wrefresh(wind);
    cur_char = new_string;
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + (int)(cur_char - new_string))) != '\n')
    {

        /* Handle valid characters                                            */
        if (user_input >= 32 && user_input <= 126 && (int)(cur_char - new_string) < string_len - 1)
        {
            *cur_char = (char)user_input;
            *++cur_char = '\0';
        }

        /* Handle backspace                                                   */
        if ((user_input == 127  || user_input == KEY_BACKSPACE || user_input == 8) && (int)(cur_char - new_string) > 0)
        {
            mvwaddch(wind, ycord, xcord + prompt_len + (int)(cur_char - new_string) - 1, ' ');
            *--cur_char = '\0';
        }

        /* Show user input progress                                           */
        mvwaddstr(wind, ycord, xcord + prompt_len, new_string);
        wrefresh(wind);
    }
    
    /* Return string                                                          */
    return new_string;
}

/******************************************************************************/
/*                      Allow the user to edit a string                       */
/******************************************************************************/
void curses_edit_string(WINDOW *wind, int ycord, int xcord, const char *prompt, int string_len, char *edit_string)
{
    char *cur_char = (char *)prompt; /* The current character in the prompt   */
    int  user_input = 0,             /* The user's last key press             */
         prompt_len = 0;             /* The length of the input prompt        */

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
    
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + (int)(cur_char - edit_string))) != '\n')
    {
        if (user_input >= 32 && user_input <= 126 && (int)(cur_char - edit_string) < string_len - 1)
        {
            *cur_char = (char)user_input;
            *++cur_char = '\0';
        }
        if ((user_input == 127 || user_input == KEY_BACKSPACE || user_input == 8) && (int)(cur_char - edit_string) > 0)
        {
            mvwaddch(wind, ycord, xcord + prompt_len + (int)(cur_char - edit_string) - 1, ' ');
            *--cur_char = '\0';
        }
        mvwaddstr(wind, ycord, xcord + prompt_len, edit_string);
        wrefresh(wind);
    }

    return;
}


/******************************************************************************/
/*                        Get an integer from the user                        */
/******************************************************************************/
int curses_get_int(WINDOW *wind, int ycord, int xcord, const char *prompt, int max_int, bool allow_zero)
{
    char *cur_char = (char *)prompt, /* Points to the last character in the   */
                                     /*    string being handled               */
         output[11];                 /* Holds the current new int and         */
                                     /*    displays it to the user            */
    int  new_int = 0,                /* Holds the integer being received      */
         user_input = 0,             /* Holds user's last key press           */
         prompt_len = 0,             /* Tracks length of the input prompt     */
         input_len = 0;              /* Length of the number being entered    */
    
    /* Print the prompt                                                       */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /* Get user input                                                         */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + input_len)) != '\n' || (new_int == 0 && !allow_zero))
    {
        
        /* Handle valid digits                                                */
        if (user_input >= 48 && user_input <= 57 && new_int < max_int)
        {
            new_int *= 10;
            new_int += user_input - 48;
            input_len++;
        }
        
        /* Handle backspace                                                   */
        if ((user_input == 127 || user_input == KEY_BACKSPACE || user_input == 8) && new_int > 0)
        {
            new_int -= new_int % 10;
            new_int /= 10;
            input_len--;
        }

        /* Fix the new integer exceeding the max integer                      */
        if (new_int > max_int)
        {
            input_len = (int) log10((double) max_int) + 1;
            new_int = max_int;
        }
        
        /* Show user input progress                                           */
        mvwaddstr(wind, ycord, xcord + prompt_len, "      ");
        if (new_int > 0 || allow_zero)
        {
            sprintf(output, "%d", new_int);
            mvwaddstr(wind, ycord, xcord + prompt_len, output);
        }
        wrefresh(wind);
    }
    
    /* Return integer                                                         */
    return new_int;
}

/******************************************************************************/
/*                            Edit an integer value                           */
/******************************************************************************/
void curses_edit_int(WINDOW *wind, int ycord, int xcord, const char *prompt, int max_int, int *edit_int, bool allow_zero)
{
    char *cur_char = (char *)prompt, /* Points to the last character in the   */
                                     /*    string being handled               */
         output[11];                 /* Holds the current new int and         */
                                     /*    displays it to the user            */
    int  user_input = 0,             /* Holds user's last key press           */
         prompt_len = 0,             /* Tracks length of the input prompt     */
         input_len = 0;              /* Length of the number being entered    */

    /* Set the cursor to the correct spot                                     */
    input_len = (int) log10((double) *edit_int) + 1;

    /* Print the prompt                                                       */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
        
    /* Show user input progress                                               */
    sprintf(output, "%d", *edit_int);
    mvwaddstr(wind, ycord, xcord + prompt_len, output);
    
    /* Get user input                                                         */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + input_len)) != '\n' || (*edit_int == 0 && !allow_zero))
    {
        
        /* Handle valid digits                                                */
        if (user_input >= 48 && user_input <= 57 && *edit_int < max_int)
        {
            *edit_int *= 10;
            *edit_int += user_input - 48;
            input_len++;
        }
        
        /* Handle backspace                                                   */
        if ((user_input == 127 || user_input == KEY_BACKSPACE || user_input == 8) && edit_int > 0)
        {
            *edit_int -= *edit_int % 10;
            *edit_int /= 10;
            input_len--;
            if (input_len < 0)
            {
                input_len = 0;
            }
        }
        
        /* Fix the integer exceeding the max integer                          */
        if (*edit_int > max_int)
        {
            input_len = (int) log10((double) max_int) + 1;
            *edit_int = max_int;
        }
        
        /* Show user input progress                                           */
        mvwaddstr(wind, ycord, xcord + prompt_len, "      ");
        if (*edit_int > 0 || allow_zero)
        {
            sprintf(output, "%d", *edit_int);
            mvwaddstr(wind, ycord, xcord + prompt_len, output);
        }
        wrefresh(wind);
    }
    
    /* Return integer                                                         */
    return;
}


/******************************************************************************/
/*                         Get a float from the user                          */
/******************************************************************************/
float curses_get_float(WINDOW *wind, int ycord, int xcord, const char *prompt, float max_float, int max_decimal)
{
    char  *cur_char = (char *)prompt, /* Points to the last character in the  */
                                      /*     string being handled             */
          output[21],                 /* Holds the current new float and      */
                                      /*     displays it to the user          */
          out_format[26];             /* Holds the output format string       */
    float new_float = 0.0f,           /* Holds the new float                  */
          current_decimal = 0.1f,     /* Holds the current decimal place      */
                                      /*     being manipulated                */
          manipulate,                 /* */
          back_decimal;               /* */
    int   user_input = 0,             /* Holds user's last key press          */
          prompt_len = 0,             /* Tracks length of the input prompt    */
          input_len = 0;              /* Length of the number being entered   */
    bool  has_decimal = FALSE;

    /* char  debug[30];
       sprintf(debug, "%d %d        ", (int) log10((double) new_float), input_len);
       mvwaddstr(wind, 13, 30, debug); 
    */

    /* Prepare the output format string                                       */
    sprintf(out_format, "%%%d.%df", (int) log10((double) max_float) + 1, max_decimal);

    /* Print the prompt                                                       */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /* Show user input progress                                               */
    mvwaddstr(wind, ycord, xcord + prompt_len, "             ");
    sprintf(output, out_format, new_float);
    mvwaddstr(wind, ycord, xcord + prompt_len, output);
    
    /* Get user input                                                         */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + input_len)) != '\n')
    {
        
        /* Handle digits                                                      */
        if (user_input >= 48 && user_input <= 57)
        {

            /* Handle the digits after the decimal                            */
            if(has_decimal)
            {
                if (current_decimal >= (float) pow(10.0, -max_decimal))
                {
                    new_float += (user_input - 48) * current_decimal;
                    current_decimal /= 10;
                }
            }

            /* Handle the digits before the decimal                           */
            else
            {
                new_float *= 10;
                new_float += user_input - 48;
            }
        }

        /* Handle decimal place                                               */
        if (user_input == (int) '.')
        {
            has_decimal = TRUE;
        }
        
        /* Handle backspace                                                   */
        if (user_input == 127 || user_input == KEY_BACKSPACE || user_input == 8)
        {
            
            /* Handle numbers after the decimal                               */
            if (has_decimal)
            {
                if(fmod(new_float, 1.0f) > 0.0f)
                {
                    current_decimal *= 10.0f;
                    back_decimal = current_decimal;
                    back_decimal *= 10.0f;
                    new_float -= fmod(new_float, back_decimal);
                }
                else
                {
                    has_decimal = FALSE;
                }
            }
            
            /* Handle numbers before the decimal                              */
            else
            {
                new_float -= fmod(new_float, 10.0f);
                new_float /= 10.0f;
            }

            /* Reset current decimal if new float reaches 0                   */
            if (new_float == 0.0f)
            {
                current_decimal = 0.1f;
            }
        }
        
        /* Fix float exceeding max float                                      */
        if (new_float > max_float)
        {
            new_float = max_float;
            current_decimal = 0.1f;
            manipulate = (float) fmod((double) new_float, 0.0);
            while (fmod(manipulate, 1.0f) > 0.0f)
            {
                current_decimal /= 10.0f;
                manipulate *= 10.0f;
            }
        }

        /* Convert new float into a string                                    */
        sprintf(output, out_format, new_float);
        
        /* Set input length                                                   */
        if (new_float == 0.0f && !has_decimal)
        {
            input_len = 0;
        }
        else if (new_float == 0.0f && has_decimal)
        {
            input_len = 2;
        }
        else
        {
            input_len = (int) log10((double) new_float) + 1;
            if (has_decimal)
            {
                input_len += max_decimal + 1;
                cur_char = output;
                while (*cur_char != '\0')
                {
                    cur_char++;
                }
                cur_char--;
                while (*cur_char == '0' && cur_char != output)
                {
                    input_len--;
                    cur_char--;
                }
            }
        }

        /* Show user input progress                                           */
        mvwaddstr(wind, ycord, xcord + prompt_len, "             ");
        mvwaddstr(wind, ycord, xcord + prompt_len, output);
        wrefresh(wind);
    }
    
    /* Return integer                                                         */
    return new_float;
}

/******************************************************************************/
/*                             Edit a float value                             */
/******************************************************************************/
void curses_edit_float(WINDOW *wind, int ycord, int xcord, const char *prompt, float max_float, int max_decimal, float *edit_float)
{
    char  *cur_char = (char *)prompt, /* Points to the last character in      */
                                      /*    the string being handled          */
          output[21],                 /* Holds the current new float and      */
                                      /*    displays it to the user           */
          out_format[26];             /* Holds the output format string       */
    float current_decimal = 0.1f,     /* Holds the current decimal place      */
                                      /*     being manipulated                */
          manipulate,                 /* */
          back_decimal;               /* */
    int   user_input = 0,             /* Holds user's last key press          */
          prompt_len = 0,             /* Tracks length of the input prompt    */
          input_len = 0;              /* Length of the number being entered   */
    bool  has_decimal = FALSE;
    
    /* Prepare the output format string                                       */
    sprintf(out_format, "%%%d.%df", (int) log10((double) max_float) + 1, max_decimal);
    
    /* Print the prompt                                                       */
    while (*cur_char != '\0')
    {
        mvwaddch(wind, ycord, xcord + (int)(cur_char - prompt), *cur_char);
        cur_char++;
        prompt_len++;
    }
    
    /* Show user input progress                                               */
    mvwaddstr(wind, ycord, xcord + prompt_len, "             ");
    sprintf(output, out_format, *edit_float);
    mvwaddstr(wind, ycord, xcord + prompt_len, output);
    
    /* Set input length                                                       */
    if (*edit_float == 0.0f && !has_decimal)
    {
        input_len = 0;
    }
    else if (*edit_float == 0.0f && has_decimal)
    {
        input_len = 2;
    }
    else
    {
        input_len = (int) log10((double) *edit_float) + 1;
        if (has_decimal)
        {
            input_len++;
            manipulate = fmod(*edit_float, 1.0f);
            while (fmod(manipulate, 1.0f) > 0.0f)
            {
                input_len++;
                manipulate *= 10;
            }
        }
    }
    
    /* Get user input                                                         */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, ycord, xcord + prompt_len + input_len)) != '\n')
    {
        
        /* Handle digits                                                      */
        if (user_input >= 48 && user_input <= 57)
        {

            /* Handle the digits after the decimal                            */
            if(has_decimal)
            {
                if (current_decimal >= (float) pow(10.0, -max_decimal))
                {
                    *edit_float += (user_input - 48) * current_decimal;
                    current_decimal /= 10;
                }
            }

            /* Handle the digits before the decimal                           */
            else
            {
                *edit_float *= 10;
                *edit_float += user_input - 48;
            }
        }

        /* Handle decimal place                                               */
        if (user_input == (int) '.')
        {
            has_decimal = TRUE;
        }
        
        /* Handle backspace                                                   */
        if (user_input == 127 || user_input == KEY_BACKSPACE || user_input == 8)
        {
            
            /* Handle numbers after the decimal                               */
            if (has_decimal)
            {
                if(fmod(*edit_float, 1.0f) > 0.0f)
                {
                    current_decimal *= 10.0f;
                    back_decimal = current_decimal;
                    back_decimal *= 10.0f;
                    *edit_float -= fmod(*edit_float, back_decimal);
                }
                else
                {
                    has_decimal = FALSE;
                }
            }
            
            /* Handle numbers before the decimal                              */
            else
            {
                *edit_float -= fmod(*edit_float, 10.0f);
                *edit_float /= 10.0f;
            }

            /* Reset current decimal if new float reaches 0                   */
            if (*edit_float == 0.0f)
            {
                current_decimal = 0.1f;
            }
        }
        
        /* Fix float exceeding max float                                      */
        if (*edit_float > max_float)
        {
            *edit_float = max_float;
            current_decimal = 0.1f;
            manipulate = (float) fmod((double) *edit_float, 0.0);
            while (fmod(manipulate, 1.0f) > 0.0f)
            {
                current_decimal /= 10.0f;
                manipulate *= 10.0f;
            }
        }

        /* Convert new float into a string                                    */
        sprintf(output, out_format, *edit_float);
        
        /* Set input length                                                   */
        if (*edit_float == 0.0f && !has_decimal)
        {
            input_len = 0;
        }
        else if (*edit_float == 0.0f && has_decimal)
        {
            input_len = 2;
        }
        else
        {
            input_len = (int) log10((double) *edit_float) + 1;
            if (has_decimal)
            {
                input_len += max_decimal + 1;
                cur_char = output;
                while (*cur_char != '\0')
                {
                    cur_char++;
                }
                cur_char--;
                while (*cur_char == '0' && cur_char != output)
                {
                    input_len--;
                    cur_char--;
                }
            }
        }

        /* Show user input progress                                           */
        mvwaddstr(wind, ycord, xcord + prompt_len, "             ");
        mvwaddstr(wind, ycord, xcord + prompt_len, output);
        wrefresh(wind);
    }
    
    /* Return integer                                                         */
    return;
}

/******************************************************************************/
/*         Gets the specifications for a new assignment from the user         */
/******************************************************************************/
void curses_create_assignment(WINDOW *wind, char *file_name)
{
    assignment new_assignment, /* The generated assignment to be returned     */
               *assignment_list = get_file_assignments(file_name);
                               /* List of existing assignments                */ 
    int        maxy = getmaxy(wind), 
                               /* Maximum window height                       */
               assignment_count = count_assignments(file_name);
                               /* Number of existing assignments              */

    /* Prepare the window for the menu                                        */
    wclear(wind);
    wborder(wind, ACS_VLINE,    ACS_VLINE,    ACS_HLINE,    ACS_HLINE,
        ACS_ULCORNER, ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
    mvwaddstr(wind, 2, 2, "Create New Assignment");
    mvwaddstr(wind, maxy - 2, 2, "[enter] - Submit Value");

    /* Populate the values of the new assignment                              */
    new_assignment.id = curses_get_int(wind, 4, 2, "Enter the id number: ", 9999, FALSE);
    while (get_assignment_by_id(new_assignment.id, assignment_list, assignment_count).id != -1)
        curses_edit_int(wind, 4, 2, "Enter the id number: ", 9999, &(new_assignment.id), FALSE);
    new_assignment.completion_date = curses_get_date(wind, 6, 2, "Enter the due date: ");
    strcpy(new_assignment.name, curses_get_string(wind, 8, 2, "Enter the name: ", 31));
    new_assignment.total_points = curses_get_float(wind, 10, 2, "Enter total points for the assignment: ", 100.0f, 2);
    while (new_assignment.total_points == 0.0f)
        new_assignment.total_points = curses_get_float(wind, 10, 2, "Enter total points for the assignment: ", 100.0f, 2);
    new_assignment.earned_points = curses_get_float(wind, 12, 2, "Enter earned points for the assignment: ", new_assignment.total_points, 2);
    new_assignment.completed = curses_get_int(wind, 14, 2, "Is it completed (0 - no, 1 - yes): ", 1, TRUE);
    wclear(wind);
    
    /* Save the assignment and exit the function                              */
    free(assignment_list);
    save_file_assignment(file_name, new_assignment);
    return;
}

/******************************************************************************/
/*                        Edits an existing assignment                        */
/******************************************************************************/
void curses_edit_assignment(WINDOW *wind, assignment edit_assignment, char *file_name)
{
    int        maxy = getmaxy(wind), /* Maximum window height                 */
               user_selection = 0,   /* User's current selection              */
               user_input,           /* User's key press                      */
               assignment_count = count_assignments(file_name),
                                     /* Number of existing assignments        */
               original_id = edit_assignment.id; 
                                     /* Original ID of the assignment being   */
                                     /*    edited                             */
    char       edit_id[23],          /* The assignment id number              */
               edit_date[34],        /* The assignment due date               */
               edit_name[37],        /* The assignment name                   */
               edit_total[30],       /* The assignment total points           */
               edit_earned[30],      /* The assignment earned points          */
               edit_complete[15];    /* The assignment completion status      */
    assignment *assignment_list = get_file_assignments(file_name);
    

    /* Prepare the window for the menu                                        */
    wclear(wind);
    wborder(wind, ACS_VLINE,    ACS_VLINE,    ACS_HLINE,    ACS_HLINE,
        ACS_ULCORNER, ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
    mvwaddstr(wind, 2, 2, "Edit Assignments");
    mvwaddstr(wind, maxy - 2, 2, "[enter] - Select value  [q] - quit");
    
    /* Prepare option strings                                                 */
    sprintf(edit_id, "ID Number: %4d", edit_assignment.id);
    sprintf(edit_date, "Due Date: %02d/%02d", edit_assignment.completion_date.month, edit_assignment.completion_date.day);
    sprintf(edit_name, "Name: %s", edit_assignment.name);
    sprintf(edit_total, "Total Points: %-5.2f", edit_assignment.total_points);
    sprintf(edit_earned, "Earned Points: %-5.2f", edit_assignment.earned_points);
    sprintf(edit_complete, "Is Complete: %1d", edit_assignment.completed);
    
    /* Print option strings                                                   */
    wattron  (wind, COLOR_PAIR(8));
    mvwaddstr(wind, 4, 2, edit_id);
    wattroff (wind, COLOR_PAIR(8));
    mvwaddstr(wind, 6, 2, edit_date);
    mvwaddstr(wind, 8, 2, edit_name);
    mvwaddstr(wind, 10, 2, edit_total);
    mvwaddstr(wind, 12, 2, edit_earned);
    mvwaddstr(wind, 14, 2, edit_complete);
        
    /* Handle user input                                                      */
    wrefresh(wind);
    while ((user_input = mvwgetch(wind, 4 + 2 * user_selection, 2)) != 279 && user_input != (int) 'q')
    {
            
        /* Handle selection                                                   */
        if (user_input == 10)
        {
            
            /* Edit ID number                                                 */
            if (user_selection == 0)
            {
                curses_edit_int(wind, 4, 2, "ID number: ", 9999, &(edit_assignment.id), FALSE);
                while (get_assignment_by_id(edit_assignment.id, assignment_list, assignment_count).id != -1 && edit_assignment.id != original_id)
                    curses_edit_int(wind, 4, 2, "ID number: ", 9999, &(edit_assignment.id), FALSE);
                sprintf(edit_id, "ID Number: %4d", edit_assignment.id);
            }
            
            /* Edit due date                                                  */
            if (user_selection == 1)
            {
                curses_edit_date(wind, 6, 2, "Due Date: ", &(edit_assignment.completion_date));
                sprintf(edit_date, "Due Date: %02d/%02d", edit_assignment.completion_date.month, edit_assignment.completion_date.day);
            }
            
            /* Edit name                                                      */
            if (user_selection == 2)
            {
                curses_edit_string(wind, 8, 2, "Name: ", 31, edit_assignment.name);
                sprintf(edit_name, "Name: %s", edit_assignment.name);
            }
            
            /* Edit total points                                              */
            if (user_selection == 3)
            {
                curses_edit_float(wind, 10, 2, "Total Points: ", 100.0f, 2, &(edit_assignment.total_points));
                while (edit_assignment.total_points == 0.0f)
                {
                    curses_edit_float(wind, 10, 2, "Total Points: ", 100.0f, 2, &(edit_assignment.total_points));
                }
                sprintf(edit_total, "Total Points: %-5.2f", edit_assignment.total_points);
            }
            
            /* Edit earned points                                             */
            if (user_selection == 4)
            {
                curses_edit_float(wind, 12, 2, "Earned Points: ", edit_assignment.total_points, 2, &(edit_assignment.earned_points));
                sprintf(edit_earned, "Earned Points: %-5.2f", edit_assignment.earned_points);
            }
            
            /* Edit completed status                                          */
            if (user_selection == 5)
            {
                edit_assignment.completed = curses_get_int(wind, 14, 2, "Is Complete: ", 1, TRUE);
                sprintf(edit_complete, "Is Complete: %1d", edit_assignment.completed);
            }
            
        }
        
        /* Handle up arrow                                                    */
        if (user_input == 259)
        {
            if (user_selection > 0)
            {
                user_selection--;
            }
        }
        
        /* Handle down arrow                                                  */
        if (user_input == 258)
        {
            if (user_selection < 5)
            {
                user_selection++;
            }
        }
        
        /* Fix earned points if greater than total points                     */
        if (edit_assignment.earned_points > edit_assignment.total_points)
        {
            curses_edit_float(wind, 12, 2, "Earned Points: ", edit_assignment.earned_points, 2, &(edit_assignment.earned_points));
            sprintf(edit_earned, "Earned Points: %-5.2f", edit_assignment.earned_points);
        }
        
        /* Print ID number                                                    */
        if (user_selection == 0)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 4, 2, edit_id);
        if (user_selection == 0)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
        
        /* Print date                                                         */
        if (user_selection == 1)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 6, 2, edit_date);
        if (user_selection == 1)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
        
        /* Print name                                                         */
        if (user_selection == 2)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 8, 2, edit_name);
        if (user_selection == 2)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
        
        /* Print total points                                                 */
        if (user_selection == 3)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 10, 2, edit_total);
        if (user_selection == 3)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
        
        /* Print earned points                                                */
        if (user_selection == 4)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 12, 2, edit_earned);
        if (user_selection == 4)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
        
        /* Print completed status                                             */
        if (user_selection == 5)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 14, 2, edit_complete);
        if (user_selection == 5)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
    }
    
    /* Save the edited assignment                                             */
    delete_assignment(file_name, original_id);
    save_file_assignment(file_name, edit_assignment);

    return;
}

/******************************************************************************/
/*           Gets the specifications for a new course from the user           */
/******************************************************************************/
course curses_create_course(WINDOW *wind)
{
    course new_course,           /* The generated assignment to be returned   */
           *course_list = get_courses(); 
                                 /* List of existing courses                  */
    int    maxy = getmaxy(wind), /* Maximum window height                     */
           course_count = count_courses();
                                 /* Number of existing courses                */
    /* Prepare the window for the menu                                        */
    wclear(wind);
    wborder(wind, ACS_VLINE,    ACS_VLINE,    ACS_HLINE,    ACS_HLINE,
        ACS_ULCORNER, ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
    mvwaddstr(wind, 2, 2, "Create New Course");
    mvwaddstr(wind, maxy - 2, 2, "[enter] - Submit Value");
        
    /* Populate the values of the new assignment                              */
    new_course.id = curses_get_int(wind, 4, 2, "Enter the id number: ", 9999, FALSE);
    while (get_course_by_id(course_list, course_count, new_course.id) != NULL)
        curses_edit_int(wind, 4, 2, "Enter the id number: ", 9999, &(new_course.id), FALSE);
    strcpy(new_course.course_name, curses_get_string(wind, 6, 2, "Enter the name: ", 31));
    sprintf(new_course.file_name, "save-files/%s-assignments.bin", new_course.course_name);
    strcpy(new_course.instructor, curses_get_string(wind, 8, 2, "Enter the instructor: ", 21));
    strcpy(new_course.course_number, curses_get_string(wind, 10, 2, "Enter the course number: ", 7));
    wclear(wind);
    
    /* Return the assignment                                                  */
    return new_course;
}

/******************************************************************************/
/*                 Edits the components of an existing course                 */
/******************************************************************************/
void curses_edit_course(WINDOW *wind, course *edit_course)
{
    int    maxy = getmaxy(wind),   /* Maximum window height                   */
           user_selection = 0,     /* User's current selection                */
           user_input,             /* User's key press                        */
           course_count = count_courses(), 
                                   /* Number of existing courses              */
           original_id = edit_course->id;
                                   /* Original ID of the course being edited  */
    char   edit_id[23],            /* The course ID number                    */
           edit_name[37],          /* The course name                         */
           edit_instructor[38],    /* The instructor name                     */
           edit_course_number[30]; /* The course number                       */
    course *course_list = get_courses();
                                   /* List of existing courses                */
    
    /* Prepare the window for the menu                                        */
    wclear(wind);
    wborder(wind, ACS_VLINE,    ACS_VLINE,    ACS_HLINE,    ACS_HLINE,
        ACS_ULCORNER, ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
    mvwaddstr(wind, 2, 2, "Edit Course");
    mvwaddstr(wind, maxy - 2, 2, "[enter] - Select value  [q] - quit");
        
    /* Prepare option strings                                                 */
    sprintf(edit_id, "ID Number: %-4d", edit_course->id);
    sprintf(edit_name, "Name: %s", edit_course->course_name);
    sprintf(edit_instructor, "Instructor Name: %s", edit_course->instructor);
    sprintf(edit_course_number, "Course Number: %s", edit_course->course_number);
    
    /* Print option strings                                                   */
    wattron  (wind, COLOR_PAIR(8));
    mvwaddstr(wind, 4, 2, edit_id);
    wattroff (wind, COLOR_PAIR(8));
    mvwaddstr(wind, 6, 2, edit_name);
    mvwaddstr(wind, 8, 2, edit_instructor);
    mvwaddstr(wind, 10, 2, edit_course_number);
    
    /* Handle user input                                                      */
    while ((user_input = mvwgetch(wind, 4 + 2 * user_selection, 2)) != 279 && user_input != (int) 'q')
    {
        
        /* Handle selection                                                   */
        if (user_input == 10)
        {
            mvwaddstr(wind, maxy - 2, 2, "[enter] - Submit Value            ");
            
            /* Edit ID number                                                 */
            if (user_selection == 0)
            {
                curses_edit_int(wind, 4, 2, "ID number: ", 9999, &(edit_course->id), FALSE);
                while (get_course_by_id(course_list, course_count, edit_course->id) != NULL && edit_course->id != original_id)
                    curses_edit_int(wind, 4, 2, "ID number: ", 9999, &(edit_course->id), FALSE);
                sprintf(edit_id, "ID Number: %-4d", edit_course->id);
            }
            
            /* Edit course name                                               */
            if (user_selection == 1)
            {
                curses_edit_string(wind, 6, 2, "Name: ", 31, edit_course->course_name);
                sprintf(edit_name, "Name: %s", edit_course->course_name);
                sprintf(edit_course->file_name, "save-files/%s-assignments.bin", edit_course->course_name);
                /* sprintf(new_course.file_name, "save-files/%s-assignments.bin", new_course.course_name); */
            }
            
            /* Edit instructor                                                */
            if (user_selection == 2)
            {
                curses_edit_string(wind, 8, 2, "Instructor Name: ", 21, edit_course->instructor);
                sprintf(edit_instructor, "Instructor Name: %s", edit_course->instructor);
            }
            
            /* Edit course number                                             */
            if (user_selection == 3)
            {
                curses_edit_string(wind, 10, 2, "Course Number: ", 7, edit_course->course_number);
                sprintf(edit_course_number, "Course Number: %s", edit_course->course_number);
            }
            mvwaddstr(wind, maxy - 2, 2, "[enter] - Select value  [q] - quit");
        }
        
        mvwaddstr(wind, 4,  2, "                                                ");
        mvwaddstr(wind, 6,  2, "                                                ");
        mvwaddstr(wind, 8,  2, "                                                ");
        mvwaddstr(wind, 10, 2, "                                                ");

        /* Handle up arrow                                                    */
        if (user_input == 259)
        {
            if (user_selection > 0)
            {
                user_selection--;
            }
        }
        
        /* Handle down arrow                                                  */
        if (user_input == 258)
        {
            if (user_selection < 3)
            {
                user_selection++;
            }
        }
        
        /* Print ID number                                                    */
        if (user_selection == 0)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 4, 2, edit_id);
        if (user_selection == 0)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
        
        /* Print course name                                                  */
        if (user_selection == 1)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 6, 2, edit_name);
        if (user_selection == 1)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
        
        /* Print instructor                                                   */
        if (user_selection == 2)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 8, 2, edit_instructor);
        if (user_selection == 2)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
        
        /* Print course number                                                */
        if (user_selection == 3)
        {
            wattron(wind, COLOR_PAIR(8));
        }
        mvwaddstr(wind, 10, 2, edit_course_number);
        if (user_selection == 3)
        {
            wattroff(wind, COLOR_PAIR(8));
        }
    }
    
    return;
}

/******************************************************************************/
/*              Create a menu for the user to manipulate courses              */
/******************************************************************************/
void curses_course_menu(WINDOW *wind)
{
   course *p_course_list = get_courses(), /* Points to the list of courses   */
          *p_course_tracer_1,             /* Points to every course          */
          *p_course_tracer_2,             /* Points to every course          */
          *p_current_course = p_course_list, 
                                          /* Points to the current course    */
          *p_temp_course_list;            /* Temporary pointer for the       */
                                          /*    course list                  */
   int    user_input = '\0',              /* User input from the keyboard    */
          current_color = 3,              /* Current color on the screen     */
          course_count = count_courses(), /* Number of courses               */
          maxy = getmaxy(wind),           /* Maximum y-coordinate of the     */
                                          /*    window                       */
          scroll_offset = 0;              /* Offset for scrolling through    */
                                          /*    courses                      */
       /* assignment_count; // To be implemented in edit when the file name changes */
   char   course_line[100],
          original_name[60],
          course_file_name[100],
          course_grade[10];
       /* original_name[60]; // To be implemented in edit when the file name changes */
/* assignment *p_temp_assignment_list; // To be implemented in edit when the file name changes */
   
   start_color();                           /* Enable color if supported      */
   init_pair(1, COLOR_GREEN, COLOR_BLACK);  /* Defines the color green        */
   init_pair(2, COLOR_CYAN, COLOR_BLACK);   /* Defines the color blue         */
   init_pair(3, COLOR_WHITE, COLOR_BLACK);  /* Defines the color white        */
   init_pair(4, COLOR_YELLOW, COLOR_BLACK); /* Defines the color orange       */
   init_pair(5, COLOR_RED, COLOR_BLACK);    /* Defines the color red          */
   
   /* Get user input                                                          */
   do
   {
      switch (user_input)
      {
        /* Create course                                                      */
         case 'c': 
            /* Allocate memory for the list of courses                        */
            if ((p_temp_course_list = (course *)malloc((course_count + 1) * sizeof(course))) == NULL)
            {
                endwin();
                printf("\n\nERROR: An error occurred in curses_course_menu().");
                printf(  "\n       Unable to allocate memory for the course list.");
                printf(  "\n       Program is aborting.");
                exit  (EXIT_FAILURE);
            }
            
            p_course_tracer_2 = p_temp_course_list;
            if (p_course_list != NULL)
            {
                p_course_tracer_1 = p_course_list;
                while (p_course_tracer_1 - p_course_list < course_count)
                {
                    *p_course_tracer_2 = *p_course_tracer_1;
                    p_course_tracer_1++;
                    p_course_tracer_2++;
                }
                free(p_course_list);
            }
            *p_course_tracer_2 = curses_create_course(wind);
            course_count++;
            save_courses(p_temp_course_list, course_count);
            p_course_list = p_temp_course_list;
            p_current_course = p_course_list;
            scroll_offset = 0;
            break;

         /* Expand selected course into the assignment list                   */
         case '\n': 
            curses_assignment_menu(wind, p_current_course);
            wclear(wind);
            break;
        /* Edit course                                                        */
         case 'e': 
            sprintf(course_file_name, "save-files/%s-assignments.bin", p_current_course->course_name);
            curses_edit_course(wind, p_current_course);
            if (strcmp(original_name, p_current_course->course_name) != 0)
               rename(course_file_name, p_current_course->file_name);
            break;

        /* Delete course                                                      */
         case 'd': 
            delete_course(p_course_list, &course_count, p_current_course->id);
            save_courses (p_course_list, course_count);
            if (p_current_course - p_course_list >= course_count)
               p_current_course--;
            break;
         /* Move course selector up                                           */
         case 259: 
            if (p_current_course - p_course_list > 0)
            {
                p_current_course--;
                if (p_current_course - p_course_list < scroll_offset)
                {
                    scroll_offset--;
                }
            }
            break;

         /* Move course selector down                                         */
         case 258: 
            if (p_current_course - p_course_list < course_count - 1)
            {
                p_current_course++;
                if (p_current_course - p_course_list > maxy - 9 + scroll_offset)
                {
                    scroll_offset++;
                }
            }
            break;
      }
        
      wclear(wind);
      wborder(wind, ACS_VLINE, ACS_VLINE, ACS_HLINE, ACS_HLINE, ACS_ULCORNER,
              ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
      mvwaddstr(wind, 2, 2, "Course Menu");
      mvwaddstr(wind, 3, 2, "       Course                                                   ");
      mvwaddstr(wind, 4, 2, "ID     Number   Course Name                      Instructor Name");
      mvwaddstr(wind, 4, 90, " Grade");
      mvwaddstr(wind, maxy - 2, 2,
         "[Enter] - select   [Q]uit   [C]reate   [E]dit   [D]elete");
        
      /* Print the screen                                                     */
      p_course_tracer_1 = p_course_list + scroll_offset;
      curses_get_course_grade(p_course_list);
      if (p_course_list != NULL)
      {
         while (p_course_tracer_1 - p_course_list < maxy - 9 + scroll_offset && p_course_tracer_1 - p_course_list < course_count + scroll_offset)
         {
            if (p_course_tracer_1 == p_current_course)
               wattron(wind, COLOR_PAIR(8));

            current_color = get_color(p_course_tracer_1->course_grade);
            sprintf(course_line, "%-4d   %-6s   %-30s   %-21s", p_course_tracer_1->id, p_course_tracer_1->course_number, p_course_tracer_1->course_name, p_course_tracer_1->instructor);
            sprintf(course_grade, " %.2f", p_course_tracer_1->course_grade);
            mvwaddstr(wind, 5 + p_course_tracer_1 - p_course_list - scroll_offset, 2, course_line);
            wattron(wind, COLOR_PAIR(current_color));
            mvwaddstr(wind, 5 + p_course_tracer_1 - p_course_list - scroll_offset, 90, course_grade);
            wattroff(wind, COLOR_PAIR(current_color));
            
            if (p_course_tracer_1 == p_current_course)
               wattroff(wind, COLOR_PAIR(8));
            
            p_course_tracer_1++;
         }
      }
      wrefresh(wind);

      /* Print the screen */
      /*
      p_course_tracer_1 = p_course_list + scroll_offset;
      if (p_course_list != NULL)
         while (p_course_tracer_1 - p_course_list < maxy - 9 + scroll_offset && p_course_tracer_1 - p_course_list < course_count + scroll_offset)
         {
            if (p_course_tracer_1 == p_current_course)
               wattron(wind, COLOR_PAIR(8));
            sprintf(course_line, "%-4d   %-6s   %-30s   %-21s", p_course_tracer_1->id, p_course_tracer_1->course_number, p_course_tracer_1->course_name, p_course_tracer_1->instructor);
            mvwaddstr(wind, 5 + p_course_tracer_1 - p_course_list - scroll_offset, 2, course_line);
            if (p_course_tracer_1 == p_current_course)
               wattroff(wind, COLOR_PAIR(8));
            p_course_tracer_1++;
         }
      wrefresh(wind);
      */
    }
    while ((user_input = mvwgetch(wind, 5 + (p_current_course - p_course_list) - scroll_offset, 2)) != 'q');
    return;
    }

/******************************************************************************/
/*                       Returns the color for the grade                      */
/******************************************************************************/
int get_color(float course_grade)
{
     int current_color;        /* Current color based on grade                */
   float grade = course_grade; /* Grade percentage for the assignment         */

   /* Determine color of grade record                                         */
   if (grade >= 90.0f) /* A                                                   */
      current_color = 1;
   else
   if (grade >= 80.0f) /* B                                                   */
      current_color = 2;
   else
   if (grade >= 70.0f) /* C                                                   */
      current_color = 3;
   else
   if (grade >= 60.0f) /* D                                                   */
      current_color = 4;
   else
      current_color = 5;

   return current_color;
}

/******************************************************************************/
/*              Calculate the user's current grade in the course              */
/******************************************************************************/
void curses_get_course_grade(course *p_course_list)
{
    float current_possible      = 0.0f, /* All possible points for completed  */
                                        /*    assignments                     */
          current_total         = 0.0f, /* All achieved points for completed  */
                                        /*    assignments                     */
          points_remaining      = 0.0f, /* All possible points for            */
                                        /*    uncompleted assignments         */
          total_points_possible = 0.0f; 
                                        /* Total possible points for the      */
                                        /*     course(completed and           */
                                        /*     uncompleted)                   */
    int course_count            = count_courses(),
                                        /* Number of courses                  */
        assignment_count        = 0;    /* Number of assignments              */
    course *p_courses           = p_course_list; 
                                        /* Pointer to the list of courses     */
    assignment *p_assignment_list;      /* Pointer to the list of assignments */
                                        /*    for the current course          */

    while (p_courses - p_course_list < course_count)
    {
        p_assignment_list       = get_file_assignments(p_courses->file_name);
        assignment_count        = count_assignments(p_courses->file_name);
        
        if (p_assignment_list == NULL)
        {
            p_courses->course_grade = 0.0f;
        }
        else
        {
            current_possible        = get_all_points_possible     (p_assignment_list, assignment_count);
            current_total           = get_all_points_received     (p_assignment_list, assignment_count);
            points_remaining        = calculate_uncompleted_points(p_assignment_list, assignment_count);
            total_points_possible   = current_possible + points_remaining;
            p_courses->course_grade = current_total / current_possible * 100.0f;
        }
        p_courses++;
       
    }

    /* 
    endwin();
    printf("\n\nCP: %.2f", current_possible);
    printf("\n\nCT: %.2f", current_total);
    printf("\n\nPR: %.2f", points_remaining);
    printf("\n\nTP: %.2f", total_points_possible);
    printf("\n\nCurrent Grade: %.2f%%", current_grade_percentage);
        
    current_possible = get_all_points_possible     (p_assignment_list, assignment_count),
    current_total    = get_all_points_received     (p_assignment_list, assignment_count),
    points_remaining = calculate_uncompleted_points(p_assignment_list, assignment_count),
    total_points_possible = current_possible + points_remaining,
    current_grade_percentage = current_total / total_points_possible; [ Decimal form ]
    */

    return;
}

/******************************************************************************/
/*              Create a menu for the user to manipulate courses              */
/******************************************************************************/
void curses_assignment_menu(WINDOW *p_wind, course *p_course)
{
   assignment *p_assignment_list    = get_file_assignments(p_course->file_name),
                                 /* Pointer to the possibly filtered list of  */
                                 /*    assignments                            */
              *p_assignment_tracer_1,
                                 /* Pointer to every assignment in the list   */
              *p_current_assignment = p_assignment_list;
   int        user_input = '\0', /* The user keypress                         */
              assignment_count      = count_assignments(p_course->file_name),
                                 /* Number of assignments                     */
              maxy                  = getmaxy(p_wind),
                                 /* Maximum y-coordinate of the window        */
              scroll_offset         = 0,
                                 /* Scroll offset                             */
              filter                = 0; 
                                 /* 0 for no filter, 1 for not complete,      */
                                 /*   2 for complete                          */
   char       assignment_line[100];
                                 /* Displays the assignment information       */



   /* Get user input                                                          */
   do
   {
      switch (user_input)
      {
         case (int) '\n':
            curses_calculate_grade( p_wind, p_assignment_list, assignment_count);
            break;

         /* Create assignment                                                 */
         case (int) 'c': 
            curses_create_assignment(p_wind, p_course->file_name);
            free(p_assignment_list);
            p_assignment_list = get_file_assignments(p_course->file_name);
            assignment_count = count_assignments(p_course->file_name);
            p_current_assignment = p_assignment_list;
            scroll_offset = 0;
            break;

         /* Edit assignment                                                   */
         case (int) 'e': 
            curses_edit_assignment(p_wind, *p_current_assignment, p_course->file_name);
            p_assignment_list    = get_file_assignments(p_course->file_name);
            assignment_count     = count_assignments   (p_course->file_name);
            p_current_assignment = p_assignment_list;
            scroll_offset        = 0;
            break;
         
        /* Delete assignment                                                  */
         case (int) 'd': 
            delete_assignment(p_course->file_name, p_current_assignment->id);
            p_assignment_list = get_file_assignments(p_course->file_name);
            assignment_count = count_assignments(p_course->file_name);
            p_current_assignment = p_assignment_list;
            scroll_offset = 0;
            break;
         
         /* Move assignment selector up                                       */
         case 259: 
            if (p_current_assignment - p_assignment_list > 0)
            {
                p_current_assignment--;
                if (p_current_assignment - p_assignment_list < scroll_offset)
                    scroll_offset--;
            }
            break;
         
         /* Move assignment selector down                                     */
         case 258: 
            if (p_current_assignment - p_assignment_list < assignment_count - 1)
            {
                p_current_assignment++;
                if (p_current_assignment - p_assignment_list > maxy - 9 + scroll_offset)
                    scroll_offset++;
            }
            break;
         
         /* Sort assignment                                                   */
         case (int) 's': 
            curses_sort_assignments(p_wind, p_assignment_list, assignment_count);
            break;
         
         /* Cycle filtering                                                   */
         case (int) 'f': 
            {
               assignment *p_prev_assignment_list;
               int        new_assignment_count;
               
               /* If a filter is applied, reload the assignments list         */
               if (filter)
               {
                  free(p_assignment_list);
                  p_assignment_list    = get_file_assignments(p_course->file_name);
                  p_current_assignment = p_assignment_list;
                  assignment_count     = count_assignments(p_course->file_name);
               }
               
               p_prev_assignment_list = p_assignment_list;
               
               /* Pick the next filter mode                                   */
               filter = (filter + 1) % 3;
               
               /* If a filter is applied, filter the assignments list         */
               if (filter)
               {
                  p_assignment_list    = assignment_filter(p_assignment_list,
                     assignment_count, filter - 1, &new_assignment_count);
                  free(p_prev_assignment_list);
                  assignment_count     = new_assignment_count;
                  p_current_assignment = p_assignment_list;
                  scroll_offset = 0;
               }
            }
            break;
      }
      
      wclear (p_wind);
      wborder(p_wind, ACS_VLINE, ACS_VLINE, ACS_HLINE, ACS_HLINE, ACS_ULCORNER,
              ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
      mvwaddstr(p_wind, 2, 2, "Assignment Menu");
      mvwaddstr(p_wind, 3, 2, "                                                Total    Earned");
      mvwaddstr(p_wind, 4, 2, "ID     Date    Assignment Name                  Points   Points   Completion");
      if (filter)
      {
         wattron  (p_wind, A_BOLD);
         mvwaddstr(p_wind, maxy - 3, 70, "Filtering by: ");
         wattron  (p_wind, filter - 1 ? COLOR_PAIR(6)          : COLOR_PAIR(7)         );
         waddstr  (p_wind, filter - 1 ? "Complete"             : "Incomplete");
         wattroff (p_wind, filter - 1 ? COLOR_PAIR(6) | A_BOLD : COLOR_PAIR(7) | A_BOLD);
      }
      mvwaddstr(p_wind, maxy - 2, 2, "[Enter] - calculate grade   [Q]uit   [C]reate   [E]dit   [D]elete   cycle [F]ilter   [S]ort");

      p_assignment_tracer_1 = p_assignment_list + scroll_offset;
      if (p_assignment_list != NULL)
         while (p_assignment_tracer_1 - p_assignment_list < maxy - 9 + scroll_offset && p_assignment_tracer_1 - p_assignment_list < assignment_count + scroll_offset)
         {
            if (p_assignment_tracer_1 == p_current_assignment)
               wattron(p_wind, A_REVERSE);
            sprintf(assignment_line, "%-4d   %02d/%02d   %-30s   %-6.2f   %-6.2f   ",
                    p_assignment_tracer_1->id, p_assignment_tracer_1->completion_date.month,
                    p_assignment_tracer_1->completion_date.day, p_assignment_tracer_1->name,
                    p_assignment_tracer_1->total_points, p_assignment_tracer_1->earned_points);
            mvwaddstr(p_wind, 5 + p_assignment_tracer_1 - p_assignment_list - scroll_offset, 2, assignment_line);
            wattron (p_wind, p_assignment_tracer_1->completed ? COLOR_PAIR(6) : COLOR_PAIR(7));
            waddstr (p_wind, p_assignment_tracer_1->completed ? "Complete  " : "Incomplete");
            wattroff(p_wind, p_assignment_tracer_1->completed ? COLOR_PAIR(6) : COLOR_PAIR(7));
            if (p_assignment_tracer_1 == p_current_assignment)
               wattroff(p_wind, A_REVERSE);
            p_assignment_tracer_1++;
         }
      wrefresh(p_wind);
    }
    while ((user_input = mvwgetch(p_wind, 5 + (p_current_assignment - p_assignment_list) - scroll_offset, 2)) != 'q');
    return;
}

/******************************************************************************/
/*               Calculate the grade needed to achieve a target               */
/******************************************************************************/
void curses_calculate_grade(WINDOW *wind, assignment *p_assignment_list, int assignment_count)
{
    float points_needed    = 0.0f, 
                            /* The points needed to achieve the target grade  */
          target_grade     = get_target_grade(), 
                            /* The target grade (decimal form)                */
          current_possible = get_all_points_possible     (p_assignment_list, assignment_count),
                            /* The points currently possible                  */
          current_total    = get_all_points_received     (p_assignment_list, assignment_count),
                            /* The points currently possible                  */
          points_remaining = calculate_uncompleted_points(p_assignment_list, assignment_count),
                            /* The points remaining                           */
          total_points_possible = current_possible + points_remaining,
                            /* The total points possible                      */
          current_grade_percentage = current_total / total_points_possible; 
                            /* The current grade percentage (decimal form)    */
    char  target_line[10],  /* Display the target grade                       */
          points_line[100]; /* Display the points needed to achieve the       */
                            /*    target grade                                */
    int   user_input = 0,   /* The user kepress                               */
          max_y = getmaxy(wind);
                            /* The maximum y-coordinate of the window         */

    do
    {    
        wclear (wind);
        wborder(wind, ACS_VLINE,    ACS_VLINE,    ACS_HLINE,    ACS_HLINE,
                      ACS_ULCORNER, ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
        points_needed = ((target_grade / 100.0f) - current_grade_percentage) * total_points_possible;
        sprintf(target_line, "%.2f%%", target_grade);

        if (points_remaining > 0.0f)
        {
        mvwaddstr(wind, 2, 3, "To achieve your target grade of:");
        mvwaddstr(wind, 4, 4, target_line);
        mvwaddstr(wind, 6, 3, "You must get this many points:");
        sprintf(points_line, "%.2f (%.2f%%)", points_needed, (points_needed / points_remaining) * 100.0f);
        mvwaddstr(wind, 8, 4, points_line);
        mvwaddstr(wind, 10, 3, "over all remaining assignments.");
        }
        else if (target_grade <= current_grade_percentage * 100.0f)
        {
            mvwaddstr(wind, 2, 3, "You have already achieved your target grade of: ");
            mvwaddstr(wind, 4, 4, target_line);
        }
        else
        {
            mvwaddstr(wind, 2, 3, "You do not currently have enough points remaining");
            mvwaddstr(wind, 3, 3, "to achieve your target grade of:");
            mvwaddstr(wind, 5, 4, target_line);
        }

        mvwaddstr(wind, 12, 2, "Would you like to change the target grade?");
        mvwaddstr(wind, max_y - 2, 2, "[enter] - New Target Grade  [q] - quit");
        
        user_input = mvwgetch(wind, 2, 2);
        if(user_input == 10)
        {
            curses_set_target_grade(wind);
            target_grade = get_target_grade();
        }
    }
    while (user_input != 'q');
    wclear(wind);
    return;
}

/******************************************************************************/
/*                  Set the target grade for the user                         */
/******************************************************************************/
void curses_set_target_grade(WINDOW *wind)
{
   float target_grade;     /* The user's target grade                         */
   FILE  *tgt_grade_file;  /* Points to target grade file                     */

   do
   {
    wclear(wind);
    wborder(wind, ACS_VLINE,    ACS_VLINE,    ACS_HLINE,    ACS_HLINE,
                  ACS_ULCORNER, ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
    target_grade = curses_get_float(wind, 2, 2, "Enter your target course grade percentage: ", 100.0f, 2);
    wrefresh(wind);       
   }
   while (target_grade <= 0.0f);
   if ((tgt_grade_file = fopen(TGT_GRADE_FILE_NAME, "wb")) == NULL)
   {
      endwin();
      printf("\nERROR: Error writing to %s. Program aborting.", TGT_GRADE_FILE_NAME);
      exit(EXIT_FAILURE);
   }
   fwrite(&target_grade, sizeof(float), 1, tgt_grade_file);
   fclose(tgt_grade_file);
   return;
}

/******************************************************************************/
/*         Sort an array of assignments based on user chosen criteria         */
/******************************************************************************/
void curses_sort_assignments(WINDOW *wind, assignment *p_assignment_list, int assignment_count)
{
    compare_function compars[2]; /* Array of compare functions                */
    int cmplen = 0,              /* Length of the comparison array            */
        max_y = getmaxy(wind),   /* Maximum y-coordinate of the window        */
        user_input = 0;          /* The user kepress                          */
    char line[2];                /* Line for formatting                       */
    sprintf(line, "%d", cmplen + 1);

    do
    {
        wclear (wind);
        wborder(wind, ACS_VLINE,    ACS_VLINE,    ACS_HLINE,    ACS_HLINE,
                      ACS_ULCORNER, ACS_URCORNER, ACS_LLCORNER, ACS_LRCORNER);
        mvwaddstr(wind, 2, 2, "Sort layer: ");
        mvwprintw(wind, 2, 14, "%d", cmplen + 1);
        mvwaddstr(wind, 4, 2, "What would you like to sort by?");
        mvwaddstr(wind, 6, 3, "[a] - Title");
        mvwaddstr(wind, 7, 3, "[b] - Date");
        mvwaddstr(wind, 8, 3, "[c] - Grade");
        mvwaddstr(wind, 9, 3, "[d] - Point Value");
        mvwaddstr(wind, max_y - 2, 2, "[q] - Finish sort selection");
        
        user_input = 0;
        switch (user_input = mvwgetch(wind, 2, 2))
        {
            case 'a':
                compars[cmplen] = namecmp;
                break;
            case 'b': 
                compars[cmplen] = datecmp;
                break;
            case 'c':
                compars[cmplen] = gradepcmp;
                break;
            case 'd':
                compars[cmplen] = pointvaluecmp;
                break;
            default :
                continue;
        }
        
        cmplen++;
    }
    while (cmplen < 2 && user_input != 'q');
    
    sort(p_assignment_list, assignment_count, compars, cmplen);
    return;
}
