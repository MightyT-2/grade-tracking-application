
  

# Grade Tracking Application

## Description

This project allows students to keep track of their classes and assignments with point-based grading scales.

  

Classes and assignments are entered and stored with the following attributes:

Classes

- ID

- Class Name

- Instructor

  

Assignments

- ID

- Completion Status

- Name

- Points Earned

- Total Points (the assignment is worth)

  

Classes and assignments can be edited, and each attribute can be changed. They can then be displayed in table format to view each assignment and class.

 To manage assignments, the user simply chooses which course to work on, and the menu changes to the assignments management menu where assignments can be created, edited, viewed, and deleted.

The program also performs calculations based on the scores for each assignment. The student's current grade can be calculated and shown to the user either when displaying courses or by selecting that option in the managing assignments menu, which is based only on current progress and does not take into account remaining assignments for the semester. Also, there is an option to calculate the grades needed on future assignments to achieve a desired grade. The desired grade is entered, and the student has the option to calculate the needed grade on a single, future assignment or all future assignments at once to achieve the desired grade in the class.

All this is integrated into an ncurses UI. The ncruses library allowed us to make a more sofisticated UI. Each menu and place to get input is made with items drawn with ncurses.

## How to Use

This program is a console program, so it runs in a terminal window and accepts all key input. Download the files, compile them on your desired operating system, and use the terminal to interact with the program. Run the "grade-tracker.c" file, which contains the program's main function. Additionally, if you have used the program on another device, you can transfer your .bin file to the project's folder on your own device, and you can continue to keep track of your assignments rather than having to re-enter them.

  

## Team Members

* Ethan Black

* Hannah Eniola

* Timothy Powell

* Joseph McCurdy

Last Update: February 4, 2026