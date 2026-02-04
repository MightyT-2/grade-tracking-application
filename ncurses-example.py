import curses

def listselection(optionswin, ypos: int, xpos: int, currentoption: int, inputlist: list[str]) -> None:
    for index, entry in enumerate(inputlist):
        optionswin.addstr(xpos + index, ypos, f' {index}) {entry}', curses.color_pair(1) if index == currentoption else curses.color_pair(0))
    return

def addborder(screen) -> None:
    screen.border(curses.ACS_SBSB, curses.ACS_SBSB, curses.ACS_BSBS, curses.ACS_BSBS, curses.ACS_BSSB, curses.ACS_BBSS, curses.ACS_SSBB, curses.ACS_SBBS)
    return

def getstr(screen, ypos: int, xpos: int, promptstr: str, returnstr: str = '') -> str:
    userinput = 0
    screen.addstr(ypos, xpos, promptstr)
    while userinput != 10:

        screen.addstr(ypos, xpos + len(promptstr), returnstr + ' ')
        screen.refresh()
        userinput = screen.getch(ypos, xpos + len(promptstr) + len(returnstr))
        if userinput <= 126 and userinput >= 32:
            returnstr += chr(userinput)
        if userinput == 127:
            if len(returnstr) > 0:
                returnstr = returnstr[:-1]
    return returnstr

# Main function for the wrapper
def main(screen) -> None:

    # Prep the curses interface
    curses.start_color()
    curses.init_pair(1, curses.COLOR_BLACK, curses.COLOR_WHITE)

    # Variables
    maxy, maxx = screen.getmaxyx()
    userch = 0
    currentcourse = 0
    currentassignment = 0
    courselist = ['Software Engineering II', 'Hardware Foundations', 'Operating Systems', 'Oral Communications', 'Computer Architecture',]
    assignmentlist = ['Quiz 1', 'Quiz 2', 'Midterm', 'Final']

    # Clear screen to begin
    screen.clear()
    screen.refresh()

    # Prevent usage if terminal window is too small
    if maxy < 20 or maxx < 50:
        screen.addstr(0, 0, 'Your screen is too small, try running again. {}'.format(screen.getmaxyx()))
        screen.getkey()

    # Allow usage if terminal window is of sufficient size
    else:

        # Loop until the user quits
        while userch not in (ord('q'), ord('Q'), 27):

            # Display assignments and options
            screen.clear()
            screen.addstr(maxy - 3, maxx - 5, str(currentcourse))
            screen.addstr(maxy - 4, maxx - 5, str(userch))
            addborder(screen)
            screen.addstr(maxy - 2, 2, 'c - create  e - edit  d - delete  [enter] - manage assignments  q - quit')
            listselection(screen, 2, 2, currentcourse, courselist)

            # Get user input
            screen.refresh()
            userch = screen.getch(currentcourse + 2, 2)


            # Create course
            if userch in (ord('c'), ord('C')):
                screen.clear()
                addborder(screen)
                courselist.append(getstr(screen, 2, 2, 'Enter the new course name: '))
            
            # Edit course
            if userch in (ord('e'), ord('E')):
                screen.clear()
                addborder(screen)
                courselist[currentcourse] = getstr(screen, 2, 2, 'Enter the course name: ', courselist[currentcourse])
            
            # Delete course
            if userch in (ord('d'), ord('D')):
                courselist.pop(currentcourse)
            
            # Manage course selection
            if userch == 259:
                if currentcourse > 0:
                    currentcourse -= 1
            if userch == 258:
                if currentcourse < len(courselist) - 1:
                    currentcourse += 1
            
            # Manage Assignments
            if userch == 10:

                # Loop until the user finishes managing assignments
                while userch not in (ord('m'), ord('M'), 27):

                    # Display assignments and menu options
                    screen.clear()
                    screen.addstr(maxy - 3, maxx - 5, str(currentassignment))
                    screen.addstr(maxy - 4, maxx - 5, str(userch))
                    addborder(screen)
                    screen.addstr(maxy - 2, 2, 'c - create  e - edit  d - delete  [enter] - manage assignments  m - courses menu')
                    listselection(screen, 2, 2, currentassignment, assignmentlist)
                    screen.refresh()
                    userch = screen.getch(currentassignment + 2, 2)
                    
                    # Create assignment
                    if userch in (ord('c'), ord('C')):
                        screen.clear()
                        addborder(screen)
                        assignmentlist.append(getstr(screen, 2, 2, 'Enter the new assignment name: '))

                    # Edit assignment
                    if userch in (ord('e'), ord('E')):
                        screen.clear()
                        addborder(screen)
                        assignmentlist[currentassignment] = getstr(screen, 2, 2, 'Enter the assignment name: ', assignmentlist[currentassignment])
                    
                    # Delete assignment
                    if userch in (ord('d'), ord('D')):
                        assignmentlist.pop(currentassignment)
                    
                    # Manage assignment selection
                    if userch == 259:
                        if currentassignment > 0:
                            currentassignment -= 1
                    if userch == 258:
                        if currentassignment < len(assignmentlist) - 1:
                            currentassignment += 1

                # Keep assignment choice from affecting course choice
                userch = 0
    return

curses.wrapper(main)

# https://docs.python.org/3/howto/curses.html
# https://docs.python.org/3/library/curses.html