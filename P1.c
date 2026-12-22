#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COURSES 30
#define NAME_SIZE 120

/*
    MIT Manipal GPA and CGPA Calculator

    - Supports 8 semesters.
    - Supports both Physics and Chemistry cycles.
    - Your Chemistry-cycle Semester 1 subjects are available
      as a template.
    - Other semesters and the Physics cycle are entered manually.
    - Completion-based subjects can be recorded separately.
    - Data is not saved after the program closes.
*/

typedef struct
{
    char name[NAME_SIZE];
    double credits;

    /* Grade point for subjects counted towards GPA. */
    int point;

    /* Completion status for subjects excluded from GPA. */
    int completed;

    /* 1 = included in GPA, 0 = excluded from GPA. */
    int included;

} Course;

typedef struct
{
    Course courses[MAX_COURSES];
    int count;
    int entered;

} Semester;


/* Read a complete line of input. */
int readLine(char text[], int size)
{
    int length;
    int character;

    if (fgets(text, size, stdin) == NULL)
    {
        return 0;
    }

    length = (int)strlen(text);

    if (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = '\0';
    }
    else
    {
        /* Clear extra characters if the input is too long. */
        while ((character = getchar()) != '\n' && character != EOF)
        {
        }
    }

    return 1;
}


/* Read text that cannot be empty. */
void getText(const char prompt[], char text[], int size)
{
    do
    {
        printf("%s", prompt);

        if (readLine(text, size) == 0)
        {
            exit(0);
        }

        if (strlen(text) == 0)
        {
            printf("Please enter some text.\n");
        }

    } while (strlen(text) == 0);
}


/* Read a number within a given range. */
double getNumber(const char prompt[], double minimum, double maximum)
{
    char input[100];
    char *end;
    double value;

    while (1)
    {
        printf("%s", prompt);

        if (readLine(input, sizeof(input)) == 0)
        {
            exit(0);
        }

        value = strtod(input, &end);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end != input && *end == '\0' &&
            value >= minimum && value <= maximum)
        {
            return value;
        }

        printf("Invalid input. Enter a value from %.1f to %.1f.\n",
               minimum, maximum);
    }
}


/* Read a whole number within a given range. */
int getInteger(const char prompt[], int minimum, int maximum)
{
    double value;
    int number;

    while (1)
    {
        value = getNumber(prompt, minimum, maximum);
        number = (int)value;

        if (value == number)
        {
            return number;
        }

        printf("Please enter a whole number.\n");
    }
}


/* Convert a letter grade to a grade point. */
int getGradePoint(void)
{
    char grade[20];
    int i;

    while (1)
    {
        getText("Enter grade (A+, A, B, C, D, E, F, I or DT): ",
                grade, sizeof(grade));

        /* Convert lowercase letters to uppercase. */
        for (i = 0; grade[i] != '\0'; i++)
        {
            grade[i] = (char)toupper((unsigned char)grade[i]);
        }

        if (strcmp(grade, "A+") == 0)
        {
            return 10;
        }
        else if (strcmp(grade, "A") == 0)
        {
            return 9;
        }
        else if (strcmp(grade, "B") == 0)
        {
            return 8;
        }
        else if (strcmp(grade, "C") == 0)
        {
            return 7;
        }
        else if (strcmp(grade, "D") == 0)
        {
            return 6;
        }
        else if (strcmp(grade, "E") == 0)
        {
            return 5;
        }
        else if (strcmp(grade, "F") == 0 ||
                 strcmp(grade, "I") == 0 ||
                 strcmp(grade, "DT") == 0)
        {
            return 0;
        }
        else
        {
            printf("Invalid grade. Please try again.\n");
        }
    }
}


/* Add a subject to a semester. */
void addCourse(Semester *semester, const char name[],
               double credits, int included)
{
    Course *course;

    if (semester->count >= MAX_COURSES)
    {
        return;
    }

    course = &semester->courses[semester->count];

    snprintf(course->name, sizeof(course->name), "%s", name);

    course->credits = credits;
    course->included = included;
    course->point = -1;
    course->completed = 0;

    semester->count++;
}


/* Your Chemistry-cycle Semester 1 subjects. */
void loadChemistrySemesterOne(Semester *semester)
{
    addCourse(semester, "Applied Chemistry for Engineers", 3, 1);

    addCourse(semester, "Programming for Problem Solving", 3, 1);

    addCourse(semester, "Computational Mathematics I", 4, 1);

    addCourse(semester,
              "Engineering Mechanics and Smart Buildings", 3, 1);

    addCourse(semester, "Environmental Studies", 2, 1);

    addCourse(semester,
              "Fundamentals of Electrical Engineering", 3, 1);

    addCourse(semester,
              "Programming for Problem Solving Lab", 1, 1);

    addCourse(semester,
              "Computer Aided Engineering Graphics", 1, 1);

    addCourse(semester,
              "Universal Human Values and Professional Ethics (MLC)",
              1, 0);

    addCourse(semester,
              "Human Rights and Constitution (MLC)",
              1, 0);
}


/* Enter subjects and results for one semester. */
void enterSemester(Semester *semester, int semesterNumber, int cycle)
{
    Semester temporary = {0};

    int mode;
    int numberOfCourses;
    int included;
    int i;

    double credits;

    char name[NAME_SIZE];

    printf("\n----------------------------------------\n");
    printf("              SEMESTER %d\n", semesterNumber);
    printf("----------------------------------------\n");

    if (semesterNumber == 1 && cycle == 2)
    {
        printf("1. Load Chemistry-cycle Semester 1 template\n");
        printf("2. Enter subjects manually\n");

        mode = getInteger("Enter your choice: ", 1, 2);
    }
    else
    {
        mode = 2;

        printf("Enter your subjects using your result or timetable.\n");
    }

    if (mode == 1)
    {
        loadChemistrySemesterOne(&temporary);
    }
    else
    {
        numberOfCourses =
            getInteger("Enter number of subjects (1 to 30): ",
                       1, MAX_COURSES);

        for (i = 0; i < numberOfCourses; i++)
        {
            printf("\nSubject %d\n", i + 1);

            getText("Enter subject name: ", name, sizeof(name));

            credits = getNumber("Enter credits (0.5 to 30): ",
                                0.5, 30);

            included = getInteger(
                "Does this subject count towards GPA? "
                "(1 = Yes, 0 = No): ",
                0, 1);

            addCourse(&temporary, name, credits, included);
        }
    }

    printf("\nEnter your grades and completion statuses.\n");
    printf("Confirm the credits using your student portal.\n");

    for (i = 0; i < temporary.count; i++)
    {
        Course *course = &temporary.courses[i];

        printf("\n%d. %s\n", i + 1, course->name);

        if (mode == 1)
        {
            printf("Template credits: %.1f\n", course->credits);

            course->credits =
                getNumber("Confirm credits by entering them: ",
                          0.5, 30);
        }

        if (course->included == 1)
        {
            course->point = getGradePoint();
        }
        else
        {
            course->completed =
                getInteger("Completed? (1 = Yes, 0 = No): ",
                           0, 1);
        }
    }

    temporary.entered = 1;

    /* Copy the completed semester into the main array. */
    *semester = temporary;
}


/* Display semester GPAs and the overall CGPA. */
void displayReport(const Semester semesters[])
{
    int i;
    int j;
    int anySemester = 0;

    double semesterPoints;
    double semesterCredits;

    double totalPoints = 0;
    double totalCredits = 0;
    double completedExcludedCredits = 0;

    printf("\n========================================\n");
    printf("              GPA REPORT\n");
    printf("========================================\n");

    for (i = 0; i < 8; i++)
    {
        if (semesters[i].entered == 1)
        {
            const Semester *semester = &semesters[i];

            anySemester = 1;
            semesterPoints = 0;
            semesterCredits = 0;

            for (j = 0; j < semester->count; j++)
            {
                const Course *course = &semester->courses[j];

                if (course->included == 1)
                {
                    semesterPoints =
                        semesterPoints +
                        (course->credits * course->point);

                    semesterCredits =
                        semesterCredits + course->credits;
                }
                else if (course->completed == 1)
                {
                    completedExcludedCredits =
                        completedExcludedCredits + course->credits;
                }
            }

            printf("\nSemester %d\n", i + 1);

            if (semesterCredits > 0)
            {
                printf("GPA: %.2f\n",
                       semesterPoints / semesterCredits);

                printf("GPA-counted credits: %.1f\n",
                       semesterCredits);

                printf("Weighted points: %.1f\n",
                       semesterPoints);
            }
            else
            {
                printf("GPA unavailable: no GPA-counted subjects.\n");
            }

            for (j = 0; j < semester->count; j++)
            {
                const Course *course = &semester->courses[j];

                if (course->included == 0)
                {
                    if (course->completed == 1)
                    {
                        printf("%s: Completed (%.1f credits)\n",
                               course->name, course->credits);
                    }
                    else
                    {
                        printf("%s: Not completed (%.1f credits)\n",
                               course->name, course->credits);
                    }
                }
            }

            totalPoints = totalPoints + semesterPoints;
            totalCredits = totalCredits + semesterCredits;
        }
    }

    if (anySemester == 0)
    {
        printf("\nNo semester results have been entered yet.\n");
        return;
    }

    printf("\n----------------------------------------\n");

    if (totalCredits > 0)
    {
        printf("Overall CGPA for entered semesters: %.2f\n",
               totalPoints / totalCredits);
    }
    else
    {
        printf("Overall CGPA is unavailable.\n");
    }

    printf("Total GPA-counted credits: %.1f\n", totalCredits);

    printf("Completed credits excluded from GPA: %.1f\n",
           completedExcludedCredits);

    printf("----------------------------------------\n");

    printf("Note: The result includes only the semesters entered.\n");
    printf("Check special repeat or retake rules with MIT.\n");
}


int main(void)
{
    Semester semesters[8] = {0};

    int cycle;
    int choice;
    int semesterNumber;
    int replace;

    printf("========================================\n");
    printf("     MIT GPA AND CGPA CALCULATOR\n");
    printf("========================================\n");

    printf("\nChoose your first-year cycle:\n");
    printf("1. Physics Cycle\n");
    printf("2. Chemistry Cycle\n");

    cycle = getInteger("Enter your choice: ", 1, 2);

    printf("\nResults stay in memory only until the program closes.\n");
    printf("Use your portal to confirm credits and GPA inclusion.\n");

    while (1)
    {
        printf("\n========================================\n");
        printf("                 MENU\n");
        printf("========================================\n");

        printf("1. Enter or replace a semester\n");
        printf("2. Show GPA and CGPA report\n");
        printf("3. Exit\n");

        choice = getInteger("Enter your choice: ", 1, 3);

        if (choice == 1)
        {
            semesterNumber =
                getInteger("Enter semester number (1 to 8): ",
                           1, 8);

            if (semesters[semesterNumber - 1].entered == 1)
            {
                replace = getInteger(
                    "This semester already has data. Replace it? "
                    "(1 = Yes, 0 = No): ",
                    0, 1);

                if (replace == 0)
                {
                    continue;
                }
            }

            enterSemester(&semesters[semesterNumber - 1],
                          semesterNumber, cycle);

            printf("\nSemester recorded for this session.\n");
        }
        else if (choice == 2)
        {
            displayReport(semesters);
        }
        else
        {
            printf("\nThank you for using the GPA calculator!\n");
            break;
        }
    }

    return 0;
}