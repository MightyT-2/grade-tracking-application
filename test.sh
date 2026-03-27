#!/bin/bash
# Builds the test.

gcc courseSortingTest.c unit-test-driver.c -o test -lm -Wall # -Werror
