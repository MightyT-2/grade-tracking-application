#include "gtlib.h"
#include "gtlib-tests.h"
#include <string.h>
#include <stdlib.h>

course *create_diff_num_list(int *p_course_count)
{
    course *p_course_list;
    course *p_current_course;
    
    *p_course_count = 10;

    if ((p_course_list = (course *)calloc(*p_course_count, sizeof(course))) == NULL)
    {
        printf("\n\nERROR: An error occurred in test_diff_num_list().");
        printf(  "\n       Unable to allocate memory for the assignment filter.");
        printf(    "       Program is aborting.");
        exit  (1);
    }

    p_current_course = p_course_list;

    /* Course 1  */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "Introduction to Programming");
    strcpy(p_current_course->course_number, "CS 101");
    strcpy(p_current_course->file_name,     "Introduction to Programming.txt");
    p_current_course->id                  = 1;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 2  */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "Software Engineering I");
    strcpy(p_current_course->course_number, "CS 141");
    strcpy(p_current_course->file_name,     "Software Engineering I.txt");
    p_current_course->id                  = 2;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
        p_current_course++;

    /* Course 3  */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "Documentation");
    strcpy(p_current_course->course_number, "CS 102");
    strcpy(p_current_course->file_name,     "Documentation.txt");
    p_current_course->id                  = 3;
    strcpy(p_current_course->instructor,    "Dr. Howell");
        p_current_course++;

    /* Course 4  */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "General Programming");
    strcpy(p_current_course->course_number, "CS 111");
    strcpy(p_current_course->file_name,     "General Programming.txt");
    p_current_course->id                  = 4;
    strcpy(p_current_course->instructor,    "Dr. Plain");
        p_current_course++;

    /* Course 5  */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "Computer History");
    strcpy(p_current_course->course_number, "CS 201");
    strcpy(p_current_course->file_name,     "Computer History.txt");
    p_current_course->id                  = 5;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
        p_current_course++;

    /* Course 6  */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "Data Structures");
    strcpy(p_current_course->course_number, "CS 201");
    strcpy(p_current_course->file_name,     "Data Structures.txt");
    p_current_course->id                  = 6;
    strcpy(p_current_course->instructor,    "Dr. Howell");
        p_current_course++;

    /* Course 7  */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "Physics I");
    strcpy(p_current_course->course_number, "CS 211");
    strcpy(p_current_course->file_name,     "Physics I.txt");
    p_current_course->id                  = 7;
    strcpy(p_current_course->instructor,    "Dr. Geary");
        p_current_course++;

    /* Course 8  */
    p_current_course->course_grade        = 'C';
    strcpy(p_current_course->course_name,   "Assembly");
    strcpy(p_current_course->course_number, "CS 202");
    strcpy(p_current_course->file_name,     "Assembly.txt");
    p_current_course->id                  = 8;
    strcpy(p_current_course->instructor,    "Mr. Plain");
        p_current_course++;

    /* Course 9  */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "Intro to Database");
    strcpy(p_current_course->course_number, "CS 103");
    strcpy(p_current_course->file_name,     "Intro to Database.txt");
    p_current_course->id                  = 9;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
        p_current_course++;

    /* Course 10 */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "Theory of Computation");
    strcpy(p_current_course->course_number, "CS 242");
    strcpy(p_current_course->file_name,     "Theory of Computation.txt");
    p_current_course->id                  = 10;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    return p_course_list;
}

course *create_large_course_list(int *p_course_count)
{
    course *p_course_list;
    course *p_current_course;
    
    *p_course_count = 100;

    if ((p_course_list = (course *)calloc(*p_course_count, sizeof(course))) == NULL)
    {
        printf("\n\nERROR: An error occurred in test_diff_num_list().");
        printf(  "\n       Unable to allocate memory for the assignment filter.");
        printf(    "       Program is aborting.");
        exit  (1);
    }

    p_current_course = p_course_list;

    /* Course 1 */
    p_current_course->course_grade        = 87;
    strcpy(p_current_course->course_name,   "Introduction to Programming");
    strcpy(p_current_course->course_number, "CS 101");
    strcpy(p_current_course->file_name,     "introduction_to_programming.txt");
    p_current_course->id                  = 0;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 2 */
    p_current_course->course_grade        = 92;
    strcpy(p_current_course->course_name,   "Calculus I");
    strcpy(p_current_course->course_number, "MA 141");
    strcpy(p_current_course->file_name,     "calculus_i.txt");
    p_current_course->id                  = 1;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 3 */
    p_current_course->course_grade        = 78;
    strcpy(p_current_course->course_name,   "English Composition");
    strcpy(p_current_course->course_number, "EN 101");
    strcpy(p_current_course->file_name,     "english_composition.txt");
    p_current_course->id                  = 2;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 4 */
    p_current_course->course_grade        = 85;
    strcpy(p_current_course->course_name,   "General Chemistry");
    strcpy(p_current_course->course_number, "CH 111");
    strcpy(p_current_course->file_name,     "general_chemistry.txt");
    p_current_course->id                  = 3;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 5 */
    p_current_course->course_grade        = 91;
    strcpy(p_current_course->course_name,   "World History");
    strcpy(p_current_course->course_number, "HI 201");
    strcpy(p_current_course->file_name,     "world_history.txt");
    p_current_course->id                  = 4;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 6 */
    p_current_course->course_grade        = 74;
    strcpy(p_current_course->course_name,   "Data Structures");
    strcpy(p_current_course->course_number, "CS 201");
    strcpy(p_current_course->file_name,     "data_structures.txt");
    p_current_course->id                  = 5;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 7 */
    p_current_course->course_grade        = 88;
    strcpy(p_current_course->course_name,   "Physics I");
    strcpy(p_current_course->course_number, "PH 211");
    strcpy(p_current_course->file_name,     "physics_i.txt");
    p_current_course->id                  = 6;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 8 */
    p_current_course->course_grade        = 65;
    strcpy(p_current_course->course_name,   "Macroeconomics");
    strcpy(p_current_course->course_number, "EC 201");
    strcpy(p_current_course->file_name,     "macroeconomics.txt");
    p_current_course->id                  = 7;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 9 */
    p_current_course->course_grade        = 95;
    strcpy(p_current_course->course_name,   "Intro to Psychology");
    strcpy(p_current_course->course_number, "PS 101");
    strcpy(p_current_course->file_name,     "intro_to_psychology.txt");
    p_current_course->id                  = 8;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 10 */
    p_current_course->course_grade        = 82;
    strcpy(p_current_course->course_name,   "Linear Algebra");
    strcpy(p_current_course->course_number, "MA 242");
    strcpy(p_current_course->file_name,     "linear_algebra.txt");
    p_current_course->id                  = 9;
    strcpy(p_current_course->instructor,    "Mr. Nicols");
    p_current_course++;

    /* Course 11 */
    p_current_course->course_grade        = 79;
    strcpy(p_current_course->course_name,   "Discrete Mathematics");
    strcpy(p_current_course->course_number, "MA 271");
    strcpy(p_current_course->file_name,     "discrete_mathematics.txt");
    p_current_course->id                  = 10;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 12 */
    p_current_course->course_grade        = 88;
    strcpy(p_current_course->course_name,   "Computer Organization");
    strcpy(p_current_course->course_number, "CS 211");
    strcpy(p_current_course->file_name,     "computer_organization.txt");
    p_current_course->id                  = 11;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 13 */
    p_current_course->course_grade        = 73;
    strcpy(p_current_course->course_name,   "Technical Writing");
    strcpy(p_current_course->course_number, "EN 210");
    strcpy(p_current_course->file_name,     "technical_writing.txt");
    p_current_course->id                  = 12;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 14 */
    p_current_course->course_grade        = 91;
    strcpy(p_current_course->course_name,   "Organic Chemistry");
    strcpy(p_current_course->course_number, "CH 221");
    strcpy(p_current_course->file_name,     "organic_chemistry.txt");
    p_current_course->id                  = 13;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 15 */
    p_current_course->course_grade        = 84;
    strcpy(p_current_course->course_name,   "American History");
    strcpy(p_current_course->course_number, "HI 211");
    strcpy(p_current_course->file_name,     "american_history.txt");
    p_current_course->id                  = 14;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 16 */
    p_current_course->course_grade        = 70;
    strcpy(p_current_course->course_name,   "Operating Systems");
    strcpy(p_current_course->course_number, "CS 301");
    strcpy(p_current_course->file_name,     "operating_systems.txt");
    p_current_course->id                  = 15;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 17 */
    p_current_course->course_grade        = 93;
    strcpy(p_current_course->course_name,   "Physics II");
    strcpy(p_current_course->course_number, "PH 221");
    strcpy(p_current_course->file_name,     "physics_ii.txt");
    p_current_course->id                  = 16;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 18 */
    p_current_course->course_grade        = 77;
    strcpy(p_current_course->course_name,   "Microeconomics");
    strcpy(p_current_course->course_number, "EC 202");
    strcpy(p_current_course->file_name,     "microeconomics.txt");
    p_current_course->id                  = 17;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 19 */
    p_current_course->course_grade        = 86;
    strcpy(p_current_course->course_name,   "Abnormal Psychology");
    strcpy(p_current_course->course_number, "PS 211");
    strcpy(p_current_course->file_name,     "abnormal_psychology.txt");
    p_current_course->id                  = 18;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 20 */
    p_current_course->course_grade        = 90;
    strcpy(p_current_course->course_name,   "Differential Equations");
    strcpy(p_current_course->course_number, "MA 341");
    strcpy(p_current_course->file_name,     "differential_equations.txt");
    p_current_course->id                  = 19;
    strcpy(p_current_course->instructor,    "Mr. Nicols");
    p_current_course++;

    /* Course 21 */
    p_current_course->course_grade        = 83;
    strcpy(p_current_course->course_name,   "Algorithms");
    strcpy(p_current_course->course_number, "CS 311");
    strcpy(p_current_course->file_name,     "algorithms.txt");
    p_current_course->id                  = 20;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 22 */
    p_current_course->course_grade        = 76;
    strcpy(p_current_course->course_name,   "Calculus II");
    strcpy(p_current_course->course_number, "MA 241");
    strcpy(p_current_course->file_name,     "calculus_ii.txt");
    p_current_course->id                  = 21;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 23 */
    p_current_course->course_grade        = 89;
    strcpy(p_current_course->course_name,   "Creative Writing");
    strcpy(p_current_course->course_number, "EN 220");
    strcpy(p_current_course->file_name,     "creative_writing.txt");
    p_current_course->id                  = 22;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 24 */
    p_current_course->course_grade        = 72;
    strcpy(p_current_course->course_name,   "Biochemistry");
    strcpy(p_current_course->course_number, "CH 331");
    strcpy(p_current_course->file_name,     "biochemistry.txt");
    p_current_course->id                  = 23;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 25 */
    p_current_course->course_grade        = 94;
    strcpy(p_current_course->course_name,   "Modern History");
    strcpy(p_current_course->course_number, "HI 301");
    strcpy(p_current_course->file_name,     "modern_history.txt");
    p_current_course->id                  = 24;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 26 */
    p_current_course->course_grade        = 81;
    strcpy(p_current_course->course_name,   "Computer Networks");
    strcpy(p_current_course->course_number, "CS 321");
    strcpy(p_current_course->file_name,     "computer_networks.txt");
    p_current_course->id                  = 25;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 27 */
    p_current_course->course_grade        = 68;
    strcpy(p_current_course->course_name,   "Thermodynamics");
    strcpy(p_current_course->course_number, "PH 311");
    strcpy(p_current_course->file_name,     "thermodynamics.txt");
    p_current_course->id                  = 26;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 28 */
    p_current_course->course_grade        = 97;
    strcpy(p_current_course->course_name,   "International Economics");
    strcpy(p_current_course->course_number, "EC 311");
    strcpy(p_current_course->file_name,     "international_economics.txt");
    p_current_course->id                  = 27;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 29 */
    p_current_course->course_grade        = 80;
    strcpy(p_current_course->course_name,   "Cognitive Psychology");
    strcpy(p_current_course->course_number, "PS 301");
    strcpy(p_current_course->file_name,     "cognitive_psychology.txt");
    p_current_course->id                  = 28;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 30 */
    p_current_course->course_grade        = 75;
    strcpy(p_current_course->course_name,   "Statistics");
    strcpy(p_current_course->course_number, "MA 351");
    strcpy(p_current_course->file_name,     "statistics.txt");
    p_current_course->id                  = 29;
    strcpy(p_current_course->instructor,    "Mr. Nicols");
    p_current_course++;

    /* Course 31 */
    p_current_course->course_grade        = 88;
    strcpy(p_current_course->course_name,   "Database Systems");
    strcpy(p_current_course->course_number, "CS 331");
    strcpy(p_current_course->file_name,     "database_systems.txt");
    p_current_course->id                  = 30;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 32 */
    p_current_course->course_grade        = 63;
    strcpy(p_current_course->course_name,   "Multivariable Calculus");
    strcpy(p_current_course->course_number, "MA 341");
    strcpy(p_current_course->file_name,     "multivariable_calculus.txt");
    p_current_course->id                  = 31;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 33 */
    p_current_course->course_grade        = 91;
    strcpy(p_current_course->course_name,   "American Literature");
    strcpy(p_current_course->course_number, "EN 301");
    strcpy(p_current_course->file_name,     "american_literature.txt");
    p_current_course->id                  = 32;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 34 */
    p_current_course->course_grade        = 85;
    strcpy(p_current_course->course_name,   "Physical Chemistry");
    strcpy(p_current_course->course_number, "CH 341");
    strcpy(p_current_course->file_name,     "physical_chemistry.txt");
    p_current_course->id                  = 33;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 35 */
    p_current_course->course_grade        = 78;
    strcpy(p_current_course->course_name,   "Ancient Civilizations");
    strcpy(p_current_course->course_number, "HI 221");
    strcpy(p_current_course->file_name,     "ancient_civilizations.txt");
    p_current_course->id                  = 34;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 36 */
    p_current_course->course_grade        = 96;
    strcpy(p_current_course->course_name,   "Software Engineering");
    strcpy(p_current_course->course_number, "CS 341");
    strcpy(p_current_course->file_name,     "software_engineering.txt");
    p_current_course->id                  = 35;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 37 */
    p_current_course->course_grade        = 71;
    strcpy(p_current_course->course_name,   "Quantum Mechanics");
    strcpy(p_current_course->course_number, "PH 401");
    strcpy(p_current_course->file_name,     "quantum_mechanics.txt");
    p_current_course->id                  = 36;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 38 */
    p_current_course->course_grade        = 84;
    strcpy(p_current_course->course_name,   "Finance");
    strcpy(p_current_course->course_number, "EC 321");
    strcpy(p_current_course->file_name,     "finance.txt");
    p_current_course->id                  = 37;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 39 */
    p_current_course->course_grade        = 90;
    strcpy(p_current_course->course_name,   "Social Psychology");
    strcpy(p_current_course->course_number, "PS 311");
    strcpy(p_current_course->file_name,     "social_psychology.txt");
    p_current_course->id                  = 38;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 40 */
    p_current_course->course_grade        = 67;
    strcpy(p_current_course->course_name,   "Number Theory");
    strcpy(p_current_course->course_number, "MA 411");
    strcpy(p_current_course->file_name,     "number_theory.txt");
    p_current_course->id                  = 39;
    strcpy(p_current_course->instructor,    "Mr. Nicols");
    p_current_course++;

    /* Course 41 */
    p_current_course->course_grade        = 82;
    strcpy(p_current_course->course_name,   "Artificial Intelligence");
    strcpy(p_current_course->course_number, "CS 411");
    strcpy(p_current_course->file_name,     "artificial_intelligence.txt");
    p_current_course->id                  = 40;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 42 */
    p_current_course->course_grade        = 77;
    strcpy(p_current_course->course_name,   "Complex Analysis");
    strcpy(p_current_course->course_number, "MA 421");
    strcpy(p_current_course->file_name,     "complex_analysis.txt");
    p_current_course->id                  = 41;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 43 */
    p_current_course->course_grade        = 93;
    strcpy(p_current_course->course_name,   "British Literature");
    strcpy(p_current_course->course_number, "EN 311");
    strcpy(p_current_course->file_name,     "british_literature.txt");
    p_current_course->id                  = 42;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 44 */
    p_current_course->course_grade        = 86;
    strcpy(p_current_course->course_name,   "Analytical Chemistry");
    strcpy(p_current_course->course_number, "CH 351");
    strcpy(p_current_course->file_name,     "analytical_chemistry.txt");
    p_current_course->id                  = 43;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 45 */
    p_current_course->course_grade        = 74;
    strcpy(p_current_course->course_name,   "European History");
    strcpy(p_current_course->course_number, "HI 311");
    strcpy(p_current_course->file_name,     "european_history.txt");
    p_current_course->id                  = 44;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 46 */
    p_current_course->course_grade        = 89;
    strcpy(p_current_course->course_name,   "Machine Learning");
    strcpy(p_current_course->course_number, "CS 421");
    strcpy(p_current_course->file_name,     "machine_learning.txt");
    p_current_course->id                  = 45;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 47 */
    p_current_course->course_grade        = 98;
    strcpy(p_current_course->course_name,   "Electromagnetism");
    strcpy(p_current_course->course_number, "PH 321");
    strcpy(p_current_course->file_name,     "electromagnetism.txt");
    p_current_course->id                  = 46;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 48 */
    p_current_course->course_grade        = 69;
    strcpy(p_current_course->course_name,   "Econometrics");
    strcpy(p_current_course->course_number, "EC 401");
    strcpy(p_current_course->file_name,     "econometrics.txt");
    p_current_course->id                  = 47;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 49 */
    p_current_course->course_grade        = 81;
    strcpy(p_current_course->course_name,   "Developmental Psychology");
    strcpy(p_current_course->course_number, "PS 321");
    strcpy(p_current_course->file_name,     "developmental_psychology.txt");
    p_current_course->id                  = 48;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 50 */
    p_current_course->course_grade        = 95;
    strcpy(p_current_course->course_name,   "Real Analysis");
    strcpy(p_current_course->course_number, "MA 431");
    strcpy(p_current_course->file_name,     "real_analysis.txt");
    p_current_course->id                  = 49;
    strcpy(p_current_course->instructor,    "Mr. Nicols");
    p_current_course++;

    /* Course 51 */
    p_current_course->course_grade        = 73;
    strcpy(p_current_course->course_name,   "Computer Graphics");
    strcpy(p_current_course->course_number, "CS 431");
    strcpy(p_current_course->file_name,     "computer_graphics.txt");
    p_current_course->id                  = 50;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 52 */
    p_current_course->course_grade        = 87;
    strcpy(p_current_course->course_name,   "Probability Theory");
    strcpy(p_current_course->course_number, "MA 361");
    strcpy(p_current_course->file_name,     "probability_theory.txt");
    p_current_course->id                  = 51;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 53 */
    p_current_course->course_grade        = 79;
    strcpy(p_current_course->course_name,   "World Literature");
    strcpy(p_current_course->course_number, "EN 321");
    strcpy(p_current_course->file_name,     "world_literature.txt");
    p_current_course->id                  = 52;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 54 */
    p_current_course->course_grade        = 92;
    strcpy(p_current_course->course_name,   "Inorganic Chemistry");
    strcpy(p_current_course->course_number, "CH 361");
    strcpy(p_current_course->file_name,     "inorganic_chemistry.txt");
    p_current_course->id                  = 53;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 55 */
    p_current_course->course_grade        = 66;
    strcpy(p_current_course->course_name,   "Military History");
    strcpy(p_current_course->course_number, "HI 321");
    strcpy(p_current_course->file_name,     "military_history.txt");
    p_current_course->id                  = 54;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 56 */
    p_current_course->course_grade        = 85;
    strcpy(p_current_course->course_name,   "Parallel Computing");
    strcpy(p_current_course->course_number, "CS 441");
    strcpy(p_current_course->file_name,     "parallel_computing.txt");
    p_current_course->id                  = 55;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 57 */
    p_current_course->course_grade        = 76;
    strcpy(p_current_course->course_name,   "Astrophysics");
    strcpy(p_current_course->course_number, "PH 411");
    strcpy(p_current_course->file_name,     "astrophysics.txt");
    p_current_course->id                  = 56;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 58 */
    p_current_course->course_grade        = 90;
    strcpy(p_current_course->course_name,   "Game Theory");
    strcpy(p_current_course->course_number, "EC 411");
    strcpy(p_current_course->file_name,     "game_theory.txt");
    p_current_course->id                  = 57;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 59 */
    p_current_course->course_grade        = 83;
    strcpy(p_current_course->course_name,   "Neuropsychology");
    strcpy(p_current_course->course_number, "PS 411");
    strcpy(p_current_course->file_name,     "neuropsychology.txt");
    p_current_course->id                  = 58;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 60 */
    p_current_course->course_grade        = 71;
    strcpy(p_current_course->course_name,   "Topology");
    strcpy(p_current_course->course_number, "MA 451");
    strcpy(p_current_course->file_name,     "topology.txt");
    p_current_course->id                  = 59;
    strcpy(p_current_course->instructor,    "Mr. Nicols");
    p_current_course++;

    /* Course 61 */
    p_current_course->course_grade        = 94;
    strcpy(p_current_course->course_name,   "Cybersecurity");
    strcpy(p_current_course->course_number, "CS 451");
    strcpy(p_current_course->file_name,     "cybersecurity.txt");
    p_current_course->id                  = 60;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 62 */
    p_current_course->course_grade        = 80;
    strcpy(p_current_course->course_name,   "Graph Theory");
    strcpy(p_current_course->course_number, "MA 461");
    strcpy(p_current_course->file_name,     "graph_theory.txt");
    p_current_course->id                  = 61;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 63 */
    p_current_course->course_grade        = 88;
    strcpy(p_current_course->course_name,   "Linguistics");
    strcpy(p_current_course->course_number, "EN 331");
    strcpy(p_current_course->file_name,     "linguistics.txt");
    p_current_course->id                  = 62;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 64 */
    p_current_course->course_grade        = 64;
    strcpy(p_current_course->course_name,   "Polymer Chemistry");
    strcpy(p_current_course->course_number, "CH 441");
    strcpy(p_current_course->file_name,     "polymer_chemistry.txt");
    p_current_course->id                  = 63;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 65 */
    p_current_course->course_grade        = 97;
    strcpy(p_current_course->course_name,   "Asian History");
    strcpy(p_current_course->course_number, "HI 331");
    strcpy(p_current_course->file_name,     "asian_history.txt");
    p_current_course->id                  = 64;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 66 */
    p_current_course->course_grade        = 75;
    strcpy(p_current_course->course_name,   "Distributed Systems");
    strcpy(p_current_course->course_number, "CS 461");
    strcpy(p_current_course->file_name,     "distributed_systems.txt");
    p_current_course->id                  = 65;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 67 */
    p_current_course->course_grade        = 86;
    strcpy(p_current_course->course_name,   "Nuclear Physics");
    strcpy(p_current_course->course_number, "PH 421");
    strcpy(p_current_course->file_name,     "nuclear_physics.txt");
    p_current_course->id                  = 66;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 68 */
    p_current_course->course_grade        = 78;
    strcpy(p_current_course->course_name,   "Public Finance");
    strcpy(p_current_course->course_number, "EC 421");
    strcpy(p_current_course->file_name,     "public_finance.txt");
    p_current_course->id                  = 67;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 69 */
    p_current_course->course_grade        = 91;
    strcpy(p_current_course->course_name,   "Health Psychology");
    strcpy(p_current_course->course_number, "PS 421");
    strcpy(p_current_course->file_name,     "health_psychology.txt");
    p_current_course->id                  = 68;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 70 */
    p_current_course->course_grade        = 84;
    strcpy(p_current_course->course_name,   "Abstract Algebra");
    strcpy(p_current_course->course_number, "MA 471");
    strcpy(p_current_course->file_name,     "abstract_algebra.txt");
    p_current_course->id                  = 69;
    strcpy(p_current_course->instructor,    "Mr. Nicols");
    p_current_course++;

    /* Course 71 */
    p_current_course->course_grade        = 70;
    strcpy(p_current_course->course_name,   "Compiler Design");
    strcpy(p_current_course->course_number, "CS 471");
    strcpy(p_current_course->file_name,     "compiler_design.txt");
    p_current_course->id                  = 70;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 72 */
    p_current_course->course_grade        = 99;
    strcpy(p_current_course->course_name,   "Numerical Methods");
    strcpy(p_current_course->course_number, "MA 481");
    strcpy(p_current_course->file_name,     "numerical_methods.txt");
    p_current_course->id                  = 71;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 73 */
    p_current_course->course_grade        = 82;
    strcpy(p_current_course->course_name,   "Rhetoric and Persuasion");
    strcpy(p_current_course->course_number, "EN 341");
    strcpy(p_current_course->file_name,     "rhetoric_and_persuasion.txt");
    p_current_course->id                  = 72;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 74 */
    p_current_course->course_grade        = 76;
    strcpy(p_current_course->course_name,   "Environmental Chemistry");
    strcpy(p_current_course->course_number, "CH 451");
    strcpy(p_current_course->file_name,     "environmental_chemistry.txt");
    p_current_course->id                  = 73;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 75 */
    p_current_course->course_grade        = 89;
    strcpy(p_current_course->course_name,   "Latin American History");
    strcpy(p_current_course->course_number, "HI 341");
    strcpy(p_current_course->file_name,     "latin_american_history.txt");
    p_current_course->id                  = 74;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 76 */
    p_current_course->course_grade        = 61;
    strcpy(p_current_course->course_name,   "Programming Languages");
    strcpy(p_current_course->course_number, "CS 481");
    strcpy(p_current_course->file_name,     "programming_languages.txt");
    p_current_course->id                  = 75;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 77 */
    p_current_course->course_grade        = 93;
    strcpy(p_current_course->course_name,   "Optics");
    strcpy(p_current_course->course_number, "PH 331");
    strcpy(p_current_course->file_name,     "optics.txt");
    p_current_course->id                  = 76;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 78 */
    p_current_course->course_grade        = 85;
    strcpy(p_current_course->course_name,   "Urban Economics");
    strcpy(p_current_course->course_number, "EC 431");
    strcpy(p_current_course->file_name,     "urban_economics.txt");
    p_current_course->id                  = 77;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 79 */
    p_current_course->course_grade        = 72;
    strcpy(p_current_course->course_name,   "Forensic Psychology");
    strcpy(p_current_course->course_number, "PS 431");
    strcpy(p_current_course->file_name,     "forensic_psychology.txt");
    p_current_course->id                  = 78;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 80 */
    p_current_course->course_grade        = 96;
    strcpy(p_current_course->course_name,   "Mathematical Logic");
    strcpy(p_current_course->course_number, "MA 491");
    strcpy(p_current_course->file_name,     "mathematical_logic.txt");
    p_current_course->id                  = 79;
    strcpy(p_current_course->instructor,    "Mr. Nicols");
    p_current_course++;

    /* Course 81 */
    p_current_course->course_grade        = 68;
    strcpy(p_current_course->course_name,   "Embedded Systems");
    strcpy(p_current_course->course_number, "CS 491");
    strcpy(p_current_course->file_name,     "embedded_systems.txt");
    p_current_course->id                  = 80;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 82 */
    p_current_course->course_grade        = 87;
    strcpy(p_current_course->course_name,   "Combinatorics");
    strcpy(p_current_course->course_number, "MA 372");
    strcpy(p_current_course->file_name,     "combinatorics.txt");
    p_current_course->id                  = 81;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 83 */
    p_current_course->course_grade        = 74;
    strcpy(p_current_course->course_name,   "Film and Media Studies");
    strcpy(p_current_course->course_number, "EN 351");
    strcpy(p_current_course->file_name,     "film_and_media_studies.txt");
    p_current_course->id                  = 82;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 84 */
    p_current_course->course_grade        = 100;
    strcpy(p_current_course->course_name,   "Computational Chemistry");
    strcpy(p_current_course->course_number, "CH 461");
    strcpy(p_current_course->file_name,     "computational_chemistry.txt");
    p_current_course->id                  = 83;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 85 */
    p_current_course->course_grade        = 79;
    strcpy(p_current_course->course_name,   "African History");
    strcpy(p_current_course->course_number, "HI 351");
    strcpy(p_current_course->file_name,     "african_history.txt");
    p_current_course->id                  = 84;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 86 */
    p_current_course->course_grade        = 92;
    strcpy(p_current_course->course_name,   "Human Computer Interaction");
    strcpy(p_current_course->course_number, "CS 361");
    strcpy(p_current_course->file_name,     "human_computer_interaction.txt");
    p_current_course->id                  = 85;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 87 */
    p_current_course->course_grade        = 65;
    strcpy(p_current_course->course_name,   "Biophysics");
    strcpy(p_current_course->course_number, "PH 441");
    strcpy(p_current_course->file_name,     "biophysics.txt");
    p_current_course->id                  = 86;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 88 */
    p_current_course->course_grade        = 83;
    strcpy(p_current_course->course_name,   "Labor Economics");
    strcpy(p_current_course->course_number, "EC 441");
    strcpy(p_current_course->file_name,     "labor_economics.txt");
    p_current_course->id                  = 87;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 89 */
    p_current_course->course_grade        = 77;
    strcpy(p_current_course->course_name,   "Industrial Psychology");
    strcpy(p_current_course->course_number, "PS 441");
    strcpy(p_current_course->file_name,     "industrial_psychology.txt");
    p_current_course->id                  = 88;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 90 */
    p_current_course->course_grade        = 90;
    strcpy(p_current_course->course_name,   "Algebraic Geometry");
    strcpy(p_current_course->course_number, "MA 492");
    strcpy(p_current_course->file_name,     "algebraic_geometry.txt");
    p_current_course->id                  = 89;
    strcpy(p_current_course->instructor,    "Mr. Nicols");
    p_current_course++;

    /* Course 91 */
    p_current_course->course_grade        = 86;
    strcpy(p_current_course->course_name,   "Cloud Computing");
    strcpy(p_current_course->course_number, "CS 462");
    strcpy(p_current_course->file_name,     "cloud_computing.txt");
    p_current_course->id                  = 90;
    strcpy(p_current_course->instructor,    "Dr. Howell");
    p_current_course++;

    /* Course 92 */
    p_current_course->course_grade        = 62;
    strcpy(p_current_course->course_name,   "Stochastic Processes");
    strcpy(p_current_course->course_number, "MA 493");
    strcpy(p_current_course->file_name,     "stochastic_processes.txt");
    p_current_course->id                  = 91;
    strcpy(p_current_course->instructor,    "Dr. Sparks");
    p_current_course++;

    /* Course 93 */
    p_current_course->course_grade        = 95;
    strcpy(p_current_course->course_name,   "Comparative Literature");
    strcpy(p_current_course->course_number, "EN 361");
    strcpy(p_current_course->file_name,     "comparative_literature.txt");
    p_current_course->id                  = 92;
    strcpy(p_current_course->instructor,    "Cooper Statt");
    p_current_course++;

    /* Course 94 */
    p_current_course->course_grade        = 81;
    strcpy(p_current_course->course_name,   "Nuclear Chemistry");
    strcpy(p_current_course->course_number, "CH 471");
    strcpy(p_current_course->file_name,     "nuclear_chemistry.txt");
    p_current_course->id                  = 93;
    strcpy(p_current_course->instructor,    "Dr. Geary");
    p_current_course++;

    /* Course 95 */
    p_current_course->course_grade        = 73;
    strcpy(p_current_course->course_name,   "History of Science");
    strcpy(p_current_course->course_number, "HI 361");
    strcpy(p_current_course->file_name,     "history_of_science.txt");
    p_current_course->id                  = 94;
    strcpy(p_current_course->instructor,    "Dr. Hartkopf");
    p_current_course++;

    /* Course 96 */
    p_current_course->course_grade        = 98;
    strcpy(p_current_course->course_name,   "Robotics");
    strcpy(p_current_course->course_number, "CS 495");
    strcpy(p_current_course->file_name,     "robotics.txt");
    p_current_course->id                  = 95;
    strcpy(p_current_course->instructor,    "Mr. Chapel");
    p_current_course++;

    /* Course 97 */
    p_current_course->course_grade        = 84;
    strcpy(p_current_course->course_name,   "Plasma Physics");
    strcpy(p_current_course->course_number, "PH 451");
    strcpy(p_current_course->file_name,     "plasma_physics.txt");
    p_current_course->id                  = 96;
    strcpy(p_current_course->instructor,    "Mr. Plain");
    p_current_course++;

    /* Course 98 */
    p_current_course->course_grade        = 69;
    strcpy(p_current_course->course_name,   "Behavioral Economics");
    strcpy(p_current_course->course_number, "EC 451");
    strcpy(p_current_course->file_name,     "behavioral_economics.txt");
    p_current_course->id                  = 97;
    strcpy(p_current_course->instructor,    "Mr. Bazell");
    p_current_course++;

    /* Course 99 */
    p_current_course->course_grade        = 91;
    strcpy(p_current_course->course_name,   "Clinical Psychology");
    strcpy(p_current_course->course_number, "PS 451");
    strcpy(p_current_course->file_name,     "clinical_psychology.txt");
    p_current_course->id                  = 98;
    strcpy(p_current_course->instructor,    "Mr. Cauthen");
    p_current_course++;

    /* Course 100 */
    p_current_course->course_grade        = 88;
    strcpy(p_current_course->course_name,   "Set Theory");
    strcpy(p_current_course->course_number, "MA 494");
    strcpy(p_current_course->file_name,     "set_theory.txt");
    p_current_course->id                  = 99;
    strcpy(p_current_course->instructor,    "Mr. Nicols");

    return p_course_list;
}
