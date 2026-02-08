#!/bin/bash

gcc *.{c,h} -o grade-tracker -lm -lncurses # -Werror -Wall
