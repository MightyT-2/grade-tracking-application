#include <stdio.h>
#include <string.h>

struct date
{
    int year;
    int month;
    int day;
};

struct assignment
{
    struct date completion_date;
    char        name[50];
    float       points_received;
    float       points_worth;
};

struct assignment create_assignment(int year, int month, int day, char *name, float earned_points, float total_points);

int main()
{
    printf("Hello, world!\n");

    return 0;
}

struct assignment create_assignment(int year, int month, int day, char *name, float earned_points, float total_points)
{
    struct assignment a;

    a.completion_date.year  = year;
    a.completion_date.month = month;
    a.completion_date.day   = day;
    strcpy(a.name, name);
    a.earned_points         = earned_points;
    a.total_points          = total_points;

    return a;
}
