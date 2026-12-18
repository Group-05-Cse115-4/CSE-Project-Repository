#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FACULTIES 100
#define MAX_COURSES 300
#define MAX_STUDENTS 2000
#define MAX_LINE 500

typedef struct {
    char id[30];
    char name[100];
    char department[100];
    char password[50];
} Faculty;

typedef struct {
    char facultyId[30];
    char code[50];
    char title[120];
} Course;

typedef struct {
    char courseCode[50];
    long long id;
    char name[100];
    char gender[20];
    char department[50];
} Student;

Faculty faculties[MAX_FACULTIES];
Course courses[MAX_COURSES];
Student students[MAX_STUDENTS];

int facultyCount = 0, courseCount = 0, studentCount = 0;
int selectedFaculty = -1;

void clearInputLine(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

void pauseScreen(void) {
    printf("\nPress ENTER to continue...");
    getchar();
}

int readInt(const char prompt[]) {
    int value;
    char buffer[100];

    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) &&
            sscanf(buffer, "%d", &value) == 1) {
            return value;
        }
        printf("Invalid input! Please enter a number.\n");
    }
}

void readText(const char prompt[], char text[], int size) {
    printf("%s", prompt);
    if (fgets(text, size, stdin)) {
        text[strcspn(text, "\r\n")] = '\0';
    }
}

void line(void) {
    printf("====================================================================\n");
}

void header(const char title[]) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    line();
    printf("                         FACULTY PANEL\n");
    line();
    printf("  %s\n", title);
    line();
}

/* Load faculty information from faculty.txt */
int loadFaculties(void) {
    FILE *fp = fopen("faculty.txt", "r");
    char row[MAX_LINE];

    facultyCount = 0;
    if (fp == NULL) {
        printf("Error: faculty.txt file not found!\n");
        return 0;
    }

    while (fgets(row, sizeof(row), fp) && facultyCount < MAX_FACULTIES) {
        Faculty f;
        if (sscanf(row, "%29[^|]|%99[^|]|%99[^|]|%49[^\r\n]",
                   f.id, f.name, f.department, f.password) == 4) {
            faculties[facultyCount++] = f;
        }
    }
    fclose(fp);
    return facultyCount;
}

/* Load courses from courses.txt */
int loadCourses(void) {
    FILE *fp = fopen("courses.txt", "r");
    char row[MAX_LINE];

    courseCount = 0;
    if (fp == NULL) {
        printf("Error: courses.txt file not found!\n");
        return 0;
    }

    while (fgets(row, sizeof(row), fp) && courseCount < MAX_COURSES) {
        Course c;
        if (sscanf(row, "%29[^|]|%49[^|]|%119[^\r\n]",
                   c.facultyId, c.code, c.title) == 3) {
            courses[courseCount++] = c;
        }
    }
    fclose(fp);
    return courseCount;
}

/* Load student information and IDs from students.txt */
int loadStudents(void) {
    FILE *fp = fopen("students.txt", "r");
    char row[MAX_LINE];

    studentCount = 0;
    if (fp == NULL) {
        printf("Error: students.txt file not found!\n");
        return 0;
    }

    while (fgets(row, sizeof(row), fp) && studentCount < MAX_STUDENTS) {
        Student s;
        if (sscanf(row, "%49[^|]|%lld|%99[^|]|%19[^|]|%49[^\r\n]",
                   s.courseCode, &s.id, s.name, s.gender, s.department) == 5) {
            students[studentCount++] = s;
        }
    }
    fclose(fp);
    return studentCount;
}

void showFacultyList(void) {
    int i;
    printf("\nAvailable Faculty Members\n");
    line();
    for (i = 0; i < facultyCount; i++) {
        printf("%d. %-32s [%s]\n", i + 1, faculties[i].name, faculties[i].id);
        printf("   Department: %s\n", faculties[i].department);
    }
}

int selectFaculty(void) {
    int choice;
    header("FACULTY SELECTION");
    showFacultyList();
    choice = readInt("\nSelect Faculty (0 to Exit): ");

    if (choice == 0) return -1;
    if (choice < 1 || choice > facultyCount) {
        printf("\nInvalid faculty selection!\n");
        pauseScreen();
        return -2;
    }
    return choice - 1;
}

int getFacultyCourses(int facultyIndex, int indexes[]) {
    int i, count = 0;
    for (i = 0; i < courseCount; i++) {
        if (strcmp(courses[i].facultyId, faculties[facultyIndex].id) == 0) {
            indexes[count++] = i;
        }
    }
    return count;
}

void showCourses(int facultyIndex, int indexes[], int count) {
    int i;
    printf("\nAvailable Courses - %s\n", faculties[facultyIndex].name);
    line();
    for (i = 0; i < count; i++) {
        int k = indexes[i];
        printf("%d. %-25s - %s\n", i + 1, courses[k].code, courses[k].title);
    }
}

int selectCourse(int facultyIndex) {
    int indexes[MAX_COURSES], count, choice;
    count = getFacultyCourses(facultyIndex, indexes);

    if (count == 0) {
        printf("\nNo courses found for this faculty in courses.txt!\n");
        pauseScreen();
        return -1;
    }

    showCourses(facultyIndex, indexes, count);
    choice = readInt("\nSelect course number (0 to cancel): ");

    if (choice == 0) return -1;
    if (choice < 1 || choice > count) {
        printf("\nInvalid course selection!\n");
        pauseScreen();
        return -1;
    }
    return indexes[choice - 1];
}

int getCourseStudents(const char courseCode[], int indexes[]) {
    int i, count = 0;
    for (i = 0; i < studentCount; i++) {
        if (strcmp(students[i].courseCode, courseCode) == 0) {
            indexes[count++] = i;
        }
    }
    return count;
}

void showStudents(const char courseCode[]) {
    int indexes[MAX_STUDENTS], count, i, k;
    count = getCourseStudents(courseCode, indexes);

    printf("\nStudent List - %s\n", courseCode);
    line();
    printf("%-16s %-25s %-12s %-12s\n",
           "Student ID", "Student Name", "Gender", "Department");
    line();

    if (count == 0) {
        printf("No students found for this course in students.txt\n");
        return;
    }

    for (i = 0; i < count; i++) {
        k = indexes[i];
        printf("%-16lld %-25s %-12s %-12s\n",
               students[k].id, students[k].name,
               students[k].gender, students[k].department);
    }
}

void dashboard(void) {
    int indexes[MAX_COURSES], count;
    Faculty *f = &faculties[selectedFaculty];

    header("DASHBOARD - FACULTY OVERVIEW");
    printf("\nWelcome, %s!\n\n", f->name);
    printf("Faculty ID       : %s\n", f->id);
    printf("Department       : %s\n", f->department);

    count = getFacultyCourses(selectedFaculty, indexes);
    printf("Total Courses    : %d\n", count);
    printf("Total Students   : %d (all loaded from students.txt)\n", studentCount);
    showCourses(selectedFaculty, indexes, count);
    printf("\n");
    pauseScreen();
}

void takeAttendance(void) {
    int courseIndex, indexes[MAX_STUDENTS], count, i, present;
    char dateText[30];
    FILE *fp;

    header("TAKE ATTENDANCE");
    courseIndex = selectCourse(selectedFaculty);
    if (courseIndex == -1) return;

    count = getCourseStudents(courses[courseIndex].code, indexes);
    if (count == 0) {
        printf("\nNo students found for this course in students.txt!\n");
        pauseScreen();
        return;
    }

    header("TAKE ATTENDANCE");
    printf("Faculty: %s [%s]\n", faculties[selectedFaculty].name,
           faculties[selectedFaculty].id);
    printf("Course : %s - %s\n\n",
           courses[courseIndex].code, courses[courseIndex].title);
    readText("Enter date (DD-MM-YYYY): ", dateText, sizeof(dateText));

    fp = fopen("attendance.txt", "a");
    if (fp == NULL) {
        printf("\nCould not open attendance.txt!\n");
        pauseScreen();
        return;
    }

    fprintf(fp, "Faculty ID: %s | Faculty: %s | Date: %s | Course: %s\n",
            faculties[selectedFaculty].id, faculties[selectedFaculty].name,
            dateText, courses[courseIndex].code);

    printf("\nEnter attendance (1 = Present, 0 = Absent)\n\n");
    for (i = 0; i < count; i++) {
        Student *s = &students[indexes[i]];
        printf("%d. %s (ID: %lld)\n", i + 1, s->name, s->id);
        while (1) {
            present = readInt("   Attendance (1/0): ");
            if (present == 0 || present == 1) break;
            printf("   Please enter only 1 or 0.\n");
        }
        fprintf(fp, "Student ID: %lld | Name: %s | Status: %s\n",
                s->id, s->name, present ? "Present" : "Absent");
    }

    fprintf(fp, "------------------------------------------------------------\n");
    fclose(fp);

    printf("\nAttendance saved successfully in attendance.txt!\n");
    pauseScreen();
}

void viewStudent(void) {
    int courseIndex, i, found = 0;
    long long studentId;

    header("VIEW / SEARCH STUDENT");
    courseIndex = selectCourse(selectedFaculty);
    if (courseIndex == -1) return;

    showStudents(courses[courseIndex].code);
    studentId = 0;
    while (1) {
        char buffer[100];
        printf("\nEnter Student ID to search: ");
        if (fgets(buffer, sizeof(buffer), stdin) &&
            sscanf(buffer, "%lld", &studentId) == 1) break;
        printf("Invalid Student ID!\n");
    }

    for (i = 0; i < studentCount; i++) {
        if (students[i].id == studentId &&
            strcmp(students[i].courseCode, courses[courseIndex].code) == 0) {
            found = 1;
            printf("\nStudent Found!\n");
            line();
            printf("Student ID : %lld\n", students[i].id);
            printf("Name       : %s\n", students[i].name);
            printf("Gender     : %s\n", students[i].gender);
            printf("Department : %s\n", students[i].department);
            printf("Course     : %s\n", students[i].courseCode);
            line();
            break;
        }
    }

    if (!found) printf("\nStudent ID not found in this course.\n");
    pauseScreen();
}

void viewAttendanceFile(void) {
    FILE *fp;
    char row[MAX_LINE];

    header("SAVED ATTENDANCE RECORDS");
    fp = fopen("attendance.txt", "r");
    if (fp == NULL) {
        printf("\nNo attendance file found yet.\n");
    } else {
        while (fgets(row, sizeof(row), fp)) {
            printf("%s", row);
        }
        fclose(fp);
    }
    pauseScreen();
}

void facultyPanel(void) {
    int choice;
    while (1) {
        header("MAIN MENU");
        printf("\nFaculty: %s [%s]\n",
               faculties[selectedFaculty].name,
               faculties[selectedFaculty].id);
        printf("Department: %s\n\n", faculties[selectedFaculty].department);
        printf("  1. Dashboard          -> View Faculty Information\n");
        printf("  2. Take Attendance    -> Save Attendance to File\n");
        printf("  3. View Students      -> Load Student List from File\n");
        printf("  4. Search Student     -> Search by Student ID\n");
        printf("  5. View Attendance    -> Read Saved Attendance File\n");
        printf("  0. Back to Faculty Selection\n");
        line();

        choice = readInt("  Enter your choice: ");
        switch (choice) {
            case 1: dashboard(); break;
            case 2: takeAttendance(); break;
            case 3: {
                int courseIndex = selectCourse(selectedFaculty);
                if (courseIndex != -1) {
                    header("STUDENT LIST");
                    showStudents(courses[courseIndex].code);
                    pauseScreen();
                }
                break;
            }
            case 4: viewStudent(); break;
            case 5: viewAttendanceFile(); break;
            case 0: return;
            default:
                printf("\nInvalid choice! Please select 0-5.\n");
                pauseScreen();
        }
    }
}

int main(void) {
    if (!loadFaculties() || !loadCourses() || !loadStudents()) {
        printf("\nPlease keep faculty.txt, courses.txt and students.txt "
               "in the same folder as the program.\n");
        printf("Check that the files contain data in the sample format.\n");
        pauseScreen();
        return 1;
    }

    while (1) {
        int choice = selectFaculty();
        if (choice == -1) {
            header("EXIT");
            printf("\nThank you for using Faculty Panel!\n\n");
            break;
        }
        if (choice == -2) continue;

        selectedFaculty = choice;
        facultyPanel();
    }
    return 0;
}
