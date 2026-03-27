#!/bin/bash
# Builds the program.

gcc grade-tracker.c gtlib-assignment.c gtlib-courses.c gtlib-support.c gtlib-ui.c -o grade-tracker -lm -lncurses -Wall # -Werror
