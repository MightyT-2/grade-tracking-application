#!/bin/bash
# Builds the test.

gcc unit-test-driver.c courseSortingTest.c create-test-course-lists.c gtlib-courses.c gtlib-support.c gtlib-ui.c gtlib-assignment.c -o test -Wall -lncurses -lm # -Werror
