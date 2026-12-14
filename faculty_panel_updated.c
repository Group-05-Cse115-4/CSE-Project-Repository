#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FACULTIES 4
#define MAX_COURSES 9
#define MAX_STUDENTS 30
#define MAX_NAME 60
#define MAX_LINE 300

typedef struct {
    char code[45];
    char title[80];
} Course;

typedef struct {
    char name[MAX_NAME];
    char facultyId[20];
    char department[70];
    char password[30];
    Course courses[MAX_COURSES];
    int courseCount;
} Faculty;

typedef struct {
    long long id;
    char name[MAX_NAME];
    char department[20];
    char gender[10];
} Student;

Faculty faculties[MAX_FACULTIES] = {
    {
        "Lazina Ibnat Zaman", "LIZN",
        "Environmental Science and Management", "1234",
        {
            {"CHE101", "General Chemistry"},
            {"MAT120", "Calculus and Analytical Geometry I"},
            {"ENV107", "Introduction to Environmental Science"},
            {"ENV432", "Corporate Environmental Management"}
        }, 4
    },
    {
        "Ariha Arif", "AHRF",
        "English & Modern Languages", "1234",
        {
            {"ENG102", "Introduction to Composition"},
            {"ENG103", "Intermediate Composition"},
            {"ENG105", "Advanced Composition"},
            {"ENG111", "Public Speaking"}
        }, 4
    },
    {
        "Nusrat Zahan Rouf", "NRO",
        "Biochemistry & Biotechnology", "1234",
        {
            {"BIO201", "Introduction to Biochemistry & Biotechnology"},
            {"CHE201", "Biophysical Chemistry"},
            {"CHE202L", "Bioorganic Chemistry Laboratory"},
            {"BBT221", "Human Physiology"}
        }, 4
    },
    {
        "Dr. Mohammad Shifat-E-Rabbi", "MSRb",
        "Electrical and Computer Engineering", "1234",
        {
            {"CSE115", "Programming Language I"},
            {"CSE215", "Programming Language II"},
            {"CSE173", "Discrete Mathematics"},
            {"CSE440", "Artificial Intelligence"},
            {"CSE445", "Machine Learning"},
            {"CSE468", "Computer Vision"},
            {"CSE299", "Junior Design Course"},
            {"CSE499A/EEE499A/ETE499A", "Senior Design I"},
            {"CSE499B/EEE499B/ETE499B", "Senior Design II"}
        }, 9
    }
};

Student students[MAX_STUDENTS];
int selectedFaculty = -1;
int activeCourse = -1;
char activeCourseCode[50];

const char *maleNames[15] = {
    "Arian Rahman", "Sakib Hasan", "Tanvir Ahmed", "Nabil Hossain",
    "Fahim Islam", "Rafi Ahmed", "Adnan Karim", "Shahriar Kabir",
    "Mahin Chowdhury", "Tahmid Hasan", "Nafis Rahman", "Siam Hossain",
    "Abrar Islam", "Rayhan Ahmed", "Zarif Khan"
};

const char *femaleNames[15] = {
    "Nusrat Jahan", "Sadia Islam", "Mim Akter", "Ayesha Rahman",
    "Sumaiya Ahmed", "Faria Hasan", "Tasnim Chowdhury", "Maliha Karim",
    "Anika Sultana", "Raisa Hossain", "Sanjida Islam", "Mehjabin Noor",
    "Labiba Ahmed", "Samia Khan", "Tanjila Akter"
};

const int batchPrefixes[6] = {251, 252, 253, 261, 262, 263};

void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void line(void) {
    printf("====================================================================\n");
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
        if (fgets(buffer, sizeof(buffer), stdin) != NULL &&
            sscanf(buffer, "%d", &value) == 1) {
            return value;
        }
        printf("Invalid input! Please enter a number.\n");
    }
}

void readText(const char prompt[], char text[], int size) {
    printf("%s", prompt);
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }
}

void header(const char title[]) {
    clearScreen();
    line();
    printf("                         FACULTY PANEL\n");
    line();
    printf("  %s\n", title);
    line();
}

void generateStudents(int facultyIndex, int courseIndex) {
    int i;
    int globalCourse = courseIndex;

    for (i = 0; i < facultyIndex; i++) {
        globalCourse += faculties[i].courseCount;
    }

    for (i = 0; i < MAX_STUDENTS; i++) {
        int globalStudent = globalCourse * MAX_STUDENTS + i;
        int prefixIndex = (globalStudent + 5) % 6;
        long long suffix = 1245000LL + globalStudent;

        /* Include the sample ID supplied for the first roster. */
        if (globalStudent == 0) {
            prefixIndex = 5; /* 263 */
            suffix = 1245098LL;
        }

        students[i].id = (long long)batchPrefixes[prefixIndex] * 10000000LL + suffix;

        if (i % 2 == 0) {
            strcpy(students[i].name, maleNames[(i / 2 + globalCourse) % 15]);
            strcpy(students[i].gender, "Male");
        } else {
            strcpy(students[i].name, femaleNames[(i / 2 + globalCourse) % 15]);
            strcpy(students[i].gender, "Female");
        }

        switch (facultyIndex) {
            case 0: strcpy(students[i].department, "ESM"); break;
            case 1: strcpy(students[i].department, "EML"); break;
            case 2: strcpy(students[i].department, "BBT"); break;
            default: strcpy(students[i].department, "ECE"); break;
        }
    }

    strcpy(activeCourseCode, faculties[facultyIndex].courses[courseIndex].code);
    activeCourse = courseIndex;
}

void showFacultyList(void) {
    int i;
    printf("\nAvailable Faculty Members\n");
    line();
    for (i = 0; i < MAX_FACULTIES; i++) {
        printf("%d. %-32s [%s]\n", i + 1,
               faculties[i].name, faculties[i].facultyId);
        printf("   Department: %s\n", faculties[i].department);
    }
}

int selectFaculty(void) {
    int choice;
    header("FACULTY SELECTION");
    showFacultyList();
    choice = readInt("\nSelect Faculty (0 to Exit): ");

    if (choice == 0) return -1;
    if (choice < 1 || choice > MAX_FACULTIES) {
        printf("\nInvalid faculty selection!\n");
        pauseScreen();
        return -2;
    }
    return choice - 1;
}

void showCourses(void) {
    int i;
    Faculty *f = &faculties[selectedFaculty];

    printf("\nAvailable Courses - %s\n", f->name);
    line();
    for (i = 0; i < f->courseCount; i++) {
        printf("%d. %-25s - %s\n",
               i + 1, f->courses[i].code, f->courses[i].title);
    }
}

int selectCourse(void) {
    int choice;
    showCourses();
    choice = readInt("\nSelect course number (0 to cancel): ");

    if (choice == 0) return -1;
    if (choice < 1 || choice > faculties[selectedFaculty].courseCount) {
        printf("\nInvalid course selection!\n");
        pauseScreen();
        return -1;
    }

    generateStudents(selectedFaculty, choice - 1);
    return choice - 1;
}

void showStudents(void) {
    int i;
    printf("\nStudent List - %s\n", activeCourseCode);
    line();
    printf("%-14s %-23s %-10s %-8s\n",
           "Student ID", "Student Name", "Gender", "Dept.");
    line();

    for (i = 0; i < MAX_STUDENTS; i++) {
        printf("%-14lld %-23s %-10s %-8s\n",
               students[i].id, students[i].name,
               students[i].gender, students[i].department);
    }
}

void dashboard(void) {
    Faculty *f = &faculties[selectedFaculty];
    header("DASHBOARD - FACULTY OVERVIEW");

    printf("\nWelcome, %s!\n\n", f->name);
    printf("Faculty ID       : %s\n", f->facultyId);
    printf("Department       : %s\n", f->department);
    printf("Total Courses    : %d\n", f->courseCount);
    printf("Students/Course  : %d\n", MAX_STUDENTS);

    showCourses();
    printf("\n");
    pauseScreen();
}

void takeAttendance(void) {
    int courseIndex, i, present;
    char dateText[30];
    FILE *fp;

    header("TAKE ATTENDANCE");
    courseIndex = selectCourse();
    if (courseIndex == -1) return;

    header("TAKE ATTENDANCE");
    printf("Course: %s - %s\n\n",
           faculties[selectedFaculty].courses[courseIndex].code,
           faculties[selectedFaculty].courses[courseIndex].title);

    readText("Enter date (DD-MM-YYYY): ", dateText, sizeof(dateText));

    fp = fopen("attendance.txt", "a");
    if (fp == NULL) {
        printf("\nCould not open attendance.txt!\n");
        pauseScreen();
        return;
    }

    fprintf(fp, "\nFaculty: %s | Date: %s | Course: %s\n",
            faculties[selectedFaculty].name, dateText, activeCourseCode);

    printf("\nEnter attendance for each student (1 = Present, 0 = Absent)\n\n");

    for (i = 0; i < MAX_STUDENTS; i++) {
        printf("%d. %s (ID: %lld)\n", i + 1, students[i].name, students[i].id);
        while (1) {
            present = readInt("   Attendance (1/0): ");
            if (present == 0 || present == 1) break;
            printf("   Please enter only 1 or 0.\n");
        }
        fprintf(fp, "ID: %lld | Name: %s | Status: %s\n",
                students[i].id, students[i].name,
                present ? "Present" : "Absent");
    }

    fprintf(fp, "------------------------------------------------------------\n");
    fclose(fp);

    printf("\nAttendance saved successfully in attendance.txt!\n");
    pauseScreen();
}

void enterMarks(void) {
    int courseIndex, i, found = -1, mark;
    long long studentId;
    char assessment[40];
    char lineText[MAX_LINE], tempLine[MAX_LINE];
    char oldCourse[80], oldAssessment[40];
    long long oldId;
    int oldMark, updated = 0;
    FILE *fp, *temp;

    header("ENTER / UPDATE MARKS");
    courseIndex = selectCourse();
    if (courseIndex == -1) return;

    header("ENTER / UPDATE MARKS");
    printf("Course: %s - %s\n\n",
           faculties[selectedFaculty].courses[courseIndex].code,
           faculties[selectedFaculty].courses[courseIndex].title);
    showStudents();

    studentId = 0;
    while (1) {
        char buffer[100];
        printf("\nEnter Student ID: ");
        if (fgets(buffer, sizeof(buffer), stdin) &&
            sscanf(buffer, "%lld", &studentId) == 1) break;
        printf("Invalid Student ID!\n");
    }

    for (i = 0; i < MAX_STUDENTS; i++) {
        if (students[i].id == studentId) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("\nStudent ID not found in this course!\n");
        pauseScreen();
        return;
    }

    readText("Assessment name (Quiz/Mid/Final): ", assessment, sizeof(assessment));

    while (1) {
        mark = readInt("Enter marks (0-100): ");
        if (mark >= 0 && mark <= 100) break;
        printf("Marks must be between 0 and 100.\n");
    }

    fp = fopen("marks.txt", "r");
    temp = fopen("marks_temp.txt", "w");
    if (temp == NULL) {
        if (fp != NULL) fclose(fp);
        printf("\nCould not save marks!\n");
        pauseScreen();
        return;
    }

    if (fp != NULL) {
        while (fgets(lineText, sizeof(lineText), fp) != NULL) {
            strcpy(tempLine, lineText);
            if (sscanf(lineText, "%79[^|]|%lld|%39[^|]|%d",
                       oldCourse, &oldId, oldAssessment, &oldMark) == 4) {
                oldCourse[strcspn(oldCourse, "\n")] = '\0';
                oldAssessment[strcspn(oldAssessment, "\n")] = '\0';

                if (strcmp(oldCourse, activeCourseCode) == 0 &&
                    oldId == studentId &&
                    strcmp(oldAssessment, assessment) == 0) {
                    fprintf(temp, "%s|%lld|%s|%d\n",
                            activeCourseCode, studentId, assessment, mark);
                    updated = 1;
                } else {
                    fputs(tempLine, temp);
                }
            } else {
                fputs(tempLine, temp);
            }
        }
        fclose(fp);
    }

    if (!updated) {
        fprintf(temp, "%s|%lld|%s|%d\n",
                activeCourseCode, studentId, assessment, mark);
    }

    fclose(temp);
    remove("marks.txt");
    rename("marks_temp.txt", "marks.txt");

    printf("\nMarks %s successfully!\n", updated ? "updated" : "saved");
    printf("Student: %s | ID: %lld | Marks: %d\n",
           students[found].name, students[found].id, mark);
    pauseScreen();
}

void viewStudent(void) {
    int courseIndex, i, found = 0;
    long long studentId;

    header("VIEW / SEARCH STUDENT");
    courseIndex = selectCourse();
    if (courseIndex == -1) return;

    studentId = 0;
    while (1) {
        char buffer[100];
        printf("\nEnter Student ID to search: ");
        if (fgets(buffer, sizeof(buffer), stdin) &&
            sscanf(buffer, "%lld", &studentId) == 1) break;
        printf("Invalid Student ID!\n");
    }

    for (i = 0; i < MAX_STUDENTS; i++) {
        if (students[i].id == studentId) {
            found = 1;
            printf("\nStudent Found!\n");
            line();
            printf("Student ID : %lld\n", students[i].id);
            printf("Name       : %s\n", students[i].name);
            printf("Gender     : %s\n", students[i].gender);
            printf("Department : %s\n", faculties[selectedFaculty].department);
            printf("Course     : %s\n", activeCourseCode);
            line();
            break;
        }
    }

    if (!found) printf("\nNo student found with ID %lld in this course.\n", studentId);
    pauseScreen();
}

void profileSettings(void) {
    int choice;
    char newName[MAX_NAME], oldPassword[30], newPassword[30];
    Faculty *f = &faculties[selectedFaculty];

    while (1) {
        header("FACULTY PROFILE");
        printf("\nFaculty Name : %s\n", f->name);
        printf("Faculty ID   : %s\n", f->facultyId);
        printf("Department   : %s\n", f->department);
        printf("\n1. Change Name\n");
        printf("2. Change Password\n");
        printf("3. Back to Faculty Panel\n");

        choice = readInt("\nEnter your choice: ");

        if (choice == 1) {
            readText("Enter new name: ", newName, sizeof(newName));
            if (strlen(newName) > 0) {
                strcpy(f->name, newName);
                printf("\nName updated successfully!\n");
            } else {
                printf("\nName cannot be empty!\n");
            }
            pauseScreen();
        } else if (choice == 2) {
            readText("Enter current password: ", oldPassword, sizeof(oldPassword));
            if (strcmp(oldPassword, f->password) == 0) {
                readText("Enter new password: ", newPassword, sizeof(newPassword));
                if (strlen(newPassword) > 0) {
                    strcpy(f->password, newPassword);
                    printf("\nPassword changed successfully!\n");
                } else {
                    printf("\nPassword cannot be empty!\n");
                }
            } else {
                printf("\nIncorrect current password!\n");
            }
            pauseScreen();
        } else if (choice == 3) {
            return;
        } else {
            printf("\nInvalid choice!\n");
            pauseScreen();
        }
    }
}

void facultyPanel(void) {
    int choice;

    while (1) {
        header("MAIN MENU");
        printf("\nFaculty: %s [%s]\n",
               faculties[selectedFaculty].name,
               faculties[selectedFaculty].facultyId);
        printf("Department: %s\n\n", faculties[selectedFaculty].department);

        printf("  1. Dashboard          -> View Faculty Information\n");
        printf("  2. Take Attendance    -> Select Course / Attendance\n");
        printf("  3. Enter Marks        -> Select Course / Update Marks\n");
        printf("  4. View Student       -> Search Student by Course\n");
        printf("  5. Profile            -> Settings / Change Password\n");
        printf("  0. Back to Faculty Selection\n");
        line();

        choice = readInt("  Enter your choice: ");

        switch (choice) {
            case 1: dashboard(); break;
            case 2: takeAttendance(); break;
            case 3: enterMarks(); break;
            case 4: viewStudent(); break;
            case 5: profileSettings(); break;
            case 0: return;
            default:
                printf("\nInvalid choice! Please select 0-5.\n");
                pauseScreen();
        }
    }
}

int main(void) {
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
