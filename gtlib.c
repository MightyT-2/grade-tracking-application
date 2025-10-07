#include <string.h>
#include "gtlib.h"

assignment create_assignment(int month, int day, char *name, float earned_points, float total_points)
{
    assignment assignment;

    assignment.completion_date.month = month;
    assignment.completion_date.day   = day;
    strcpy(assignment.name, name);
    assignment.earned_points         = earned_points;
    assignment.total_points          = total_points;

    return assignment;
}

assigment get_assignment()
{
    // May change to fgets in the future for industry standard

    assigment assignment;

    printf("Please enter the following information:\n");

    printf(     "\tAssignment Name: ");
    fgets (     assignment.name, sizeof(assignment.name), stdin);

    printf(     "\tCompletion Month: ");
    scanf (     "%d", assignment.completion_date.month);

    printf(     "\tCompletion Date: ");
    scanf (     "%d", assignment.completion_date.day);

    printf(     "\tTotal Points of the Assignment: ");
    scanf (     "%d", assignment.total_points);

    printf(     "\tPoints Earned on the Assignment: ");
    scanf (     "%d", assignment.earned_points);

    return a;
}