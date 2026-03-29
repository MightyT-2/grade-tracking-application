#!/bin/bash
# Builds the test.

gcc unit-test-driver.c courseSortingTest.c gtlib-courses.c gtlib-support.c gtlib-ui.c gtlib-assignment.c -o test.exe -Wall -lncurses -lm # -Werror create-test-course-lists.c 
