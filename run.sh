#!/bin/bash

gcc *.{c,h} -o grade-tracker -lm -lncurses -Wall && # -Werror
./grade-tracker
