#!/bin/bash
# Builds the program.

gcc *.c -o grade-tracker -lm -lncurses -Wall # -Werror
