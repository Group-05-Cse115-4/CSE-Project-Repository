#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

#define MAX_STUDENT 100
#define MAX_COURSE 10
#define MAX_DAYS 30
#define MAX_NAME 50
#define MAX_FACULTIES 100
#define MAX_COURSES 300
#define MAX_LINE 500

// FUNCTION PROTOTYPES

void loadData();
void saveData();
void loadMarks();
void saveMarks();
void loadFees();
void saveFees();

void exiting();
void pressContinue();

void headdash();
void mainMenu();

void admin_login();
int student_login();
int faculty_login();
void lockfunction();
void adminDashboard();

void addNewStudent();
void viewAllStudents();
void searchStudent();
void deleteStudent();

void studentLogin();
void studentPanel();
void dashboard();
void viewCourses();
void viewAttendance();
void payFees();
void viewProfile();
void logout();

void facultyPanel();
void showFacultyList();
int loadFaculties();
int loadCourses();
int getFacultyCourses(int facultyIndex, int indexes[]);
int findStudentCourse(int studentIndex, const char code[], const char title[]);
void showStudents(const char courseCode[]);
void viewAttendanceFile();
void takeAttendance();
void enterMarks();
void viewStudent();
void facultyDashboard();
void profileSettings();

int findStudent(int id);
int selectCourse(int index);
void calculateGrade(int index, int courseIndex);

// MAIN FUNCTION

int main()
{
    loadData();
    loadMarks();
    loadFees();
    mainMenu();
    return 0;
}

// STRUCTURE DECLARATION (AFTER MAIN FUNCTION)

struct Course
{
    char name[50];
    char attendance[MAX_DAYS + 1];
    int totalClass;
    int presentClass;
    float quiz;
    float mid;
    float final;
    char grade;
};

struct Student
{
    int id;
    char name[50];
    char dept[40];
    char semester[20];
    float cgpa;
    char status[30];
    char password[30];
    int courseCount;
    struct Course course[MAX_COURSE];
};

// GLOBAL VARIABLES

struct Student stu[MAX_STUDENT];
int totalStudents = 0;
int currentIndex = -1;
char feeStatus[MAX_STUDENT][30];

// FACULTY INFORMATION (now loaded from faculty.txt, nothing hardcoded)

char facultyName[MAX_FACULTIES][100];
char facultyID[MAX_FACULTIES][30];

int selectedFaculty = -1;

// ADDITIONAL FACULTY AND COURSE INFORMATION
char facultyDepartment[MAX_FACULTIES][100];
char facultyPassword[MAX_FACULTIES][50];
char facultyCourseID[MAX_COURSES][30];
char facultyCourseCode[MAX_COURSES][50];
char facultyCourseTitle[MAX_COURSES][120];
int facultyCount = 0;
int courseCount = 0;

// FUNCTION DEFINITIONS

// ========================================================
// GROUP MEMBER 1: LOGIN SYSTEM, ADMIN MODULE AND MAIN CONTROL
//Md.Shahria Alam's Part
// ========================================================

void mainMenu()
{
    int choice;

    loadFaculties();
    loadCourses();

    while(1)
    {
        system("cls");
        headdash();
        printf("WELCOME TO STUDENT MANAGEMENT SYSTEM\n");
        headdash();

        printf("\n1. Admin Login");
        printf("\n2. Student Login");
        printf("\n3. Faculty Login");
        printf("\n4. Exit");

        printf("\n\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                admin_login();
                break;

            case 2:
                student_login();
                break;

            case 3:
                faculty_login();
                break;

            case 4:
                exiting();
                break;

            default:
                printf("Invalid choice!\n");
        }
    }
}
//Lock Function
void lockfunction()
{
    int i;

    for(i = 30; i > 0; i--)
    {
        printf("\rTime : %d", i);
        fflush(stdout);
        Sleep(1000);
    }

    printf("\n");
}

void admin_login()
{
    system("cls");
    char fileadm_user[70];
    char fileadm_pass[120];
    int count = 0;
    int found;
    char username[70];
    char password[120];
    FILE *fileofadmin;

    headdash();
    printf("             ADMIN LOGIN\n");
    headdash();

    while(1)
    {
        found = 0;

        printf("Username: ");
        scanf("%69s", username);

        printf("Password: ");
        scanf("%119s", password);

        fileofadmin = fopen("admin_login_info.txt", "r");

        if(fileofadmin == NULL)
        {
            printf("Could not open admin_login_info.txt!\n");
            return;
        }

        while(fscanf(fileofadmin, "%69s %119s",
                     fileadm_user, fileadm_pass) == 2)
        {
            if(strcmp(username, fileadm_user) == 0 &&
               strcmp(password, fileadm_pass) == 0)
            {
                found = 1;
                break;
            }
        }

        fclose(fileofadmin);

        if(found == 1)
        {
            printf("Login Successful!\n");
            adminDashboard();
            return;
        }
        else
        {
            count++;
            printf("Login Unsuccessful!\nAttempt: %d\nTry again.\n", count);

            if(count % 3 == 0)
            {
                printf("You are locked for 30 seconds.\n");
                lockfunction();
            }
        }
    }
}

int student_login()
{
    system("cls");
    char fileUsername[70];
    char filePassword[70];
    int found = 0;
    int count = 0;
    int inputId;
    int index;
    char username[70];
    char password[70];
    FILE *filesofstudent;

    headdash();
    printf("             STUDENT LOGIN\n");
    headdash();

    while(1)
    {
        found = 0;

        printf("Username: ");
        scanf("%69s", username);

        printf("Password: ");
        scanf("%69s", password);

        filesofstudent = fopen("student_login_info.txt", "r");

        if(filesofstudent == NULL)
        {
            printf("Could not open student_login_info.txt!\n");
            return 1;
        }

        while(fscanf(filesofstudent, "%69s %69s",
                     fileUsername, filePassword) == 2)
        {
            if(strcmp(username, fileUsername) == 0 &&
               strcmp(password, filePassword) == 0)
            {
                found = 1;
                break;
            }
        }

        fclose(filesofstudent);

        if(found == 1)
        {
            printf("Login Successful! Welcome %s.\n", username);

            /*
               The original login file contains username and password only.
               Student ID is required to open the matching student record
               used by the existing student panel.
            */
            printf("Enter your Student ID: ");
            scanf("%d", &inputId);

            index = findStudent(inputId);

            if(index == -1)
            {
                printf("Student record not found!\n");
                return 1;
            }

            currentIndex = index;
            studentPanel();
            return 0;
        }
        else
        {
            count++;
            printf("Login Unsuccessful!\nAttempt: %d\nTry again.\n", count);

            if(count % 3 == 0)
            {
                printf("You are locked for 30 seconds.\n");
                lockfunction();
            }
        }
    }
}

int faculty_login()
{
    system("cls");
    char fileUsername[70];
    char filePassword[70];
    char username[70];
    char password[70];
    int found = 0;
    int count = 0;
    FILE *fileoffaculty;

    headdash();
    printf("             FACULTY LOGIN\n");
    headdash();

    while(1)
    {
        found = 0;

        printf("Username: ");
        scanf("%69s", username);

        printf("Password: ");
        scanf("%69s", password);

        fileoffaculty = fopen("faculty_login_info.txt", "r");

        if(fileoffaculty == NULL)
        {
            printf("Could not open faculty_login_info.txt!\n");
            return 1;
        }

        while(fscanf(fileoffaculty, "%69s %69s",
                     fileUsername, filePassword) == 2)
        {
            if(strcmp(username, fileUsername) == 0 &&
               strcmp(password, filePassword) == 0)
            {
                found = 1;
                break;
            }
        }

        fclose(fileoffaculty);

        if(found == 1)
        {
            printf("Login Successful!\n");

            loadFaculties();
            loadCourses();

            if(facultyCount == 0)
            {
                printf("No faculty data found in faculty.txt!\n");
                return 1;
            }

            showFacultyList();

            if(selectedFaculty != -1)
                facultyPanel();

            return 0;
        }
        else
        {
            count++;
            printf("Login Unsuccessful!\nAttempt: %d\nTry again.\n", count);

            if(count % 3 == 0)
            {
                printf("You are locked for 30 seconds.\n");
                lockfunction();
            }
        }
    }
}

void adminDashboard()
{
    int choice;

    while(1)
    {
        system("cls");
        printf("\n===== ADMIN DASHBOARD =====\n");

        printf("1. Add New Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Save Data\n");
        printf("0. Logout\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addNewStudent();
                break;

            case 2:
                viewAllStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                saveData();
                printf("Data saved successfully!\n");
                pressContinue();
                break;

            case 0:
                return;

            default:
                printf("Invalid choice!\n");
                pressContinue();
        }
    }
}

void addNewStudent()
{
    system("cls");
    int i;

    if(totalStudents >= MAX_STUDENT)
    {
        printf("Student list is full!\n");
        pressContinue();
        return;
    }

    printf("\n===== Add New Student =====\n");

    printf("Enter Student ID: ");
    scanf("%d", &stu[totalStudents].id);

    if(findStudent(stu[totalStudents].id) != -1)
    {
        printf("Student ID already exists!\n");
        pressContinue();
        return;
    }

    printf("Enter Name: ");
    scanf(" %49[^\n]", stu[totalStudents].name);

    printf("Enter Department: ");
    scanf("%39s", stu[totalStudents].dept);

    printf("Enter Semester: ");
    scanf("%19s", stu[totalStudents].semester);

    printf("Enter Password: ");
    scanf("%29s", stu[totalStudents].password);

    strcpy(stu[totalStudents].status, "Active");

    stu[totalStudents].cgpa = 0;

    printf("How many courses? ");
    scanf("%d", &stu[totalStudents].courseCount);

    if(stu[totalStudents].courseCount < 0 ||
       stu[totalStudents].courseCount > MAX_COURSE)
    {
        stu[totalStudents].courseCount = 0;
        printf("Invalid course count!\n");
        pressContinue();
        return;
    }

    for(i = 0; i < stu[totalStudents].courseCount; i++)
    {
        printf("Enter Course %d Name: ", i + 1);
        scanf(" %49[^\n]", stu[totalStudents].course[i].name);

        stu[totalStudents].course[i].totalClass = 0;
        stu[totalStudents].course[i].presentClass = 0;
        stu[totalStudents].course[i].quiz = 0;
        stu[totalStudents].course[i].mid = 0;
        stu[totalStudents].course[i].final = 0;
        stu[totalStudents].course[i].grade = 'N';
        stu[totalStudents].course[i].attendance[0] = '\0';
    }

    strcpy(feeStatus[totalStudents], "Unpaid");
    totalStudents++;

    saveData();
    saveFees();

    printf("\nStudent added successfully!\n");
    pressContinue();
}

void viewAllStudents()
{
    system("cls");
    int i;

    printf("\n===== All Students =====\n");

    printf("\nID\tName\t\tDepartment\n");

    if(totalStudents == 0)
        printf("No student record found!\n");

    for(i = 0; i < totalStudents; i++)
    {
        printf("%d\t%s\t\t%s\n",
               stu[i].id,
               stu[i].name,
               stu[i].dept);
    }

    pressContinue();
}

void searchStudent()
{
    system("cls");
    int id;
    int index;

    printf("\nEnter Student ID: ");
    scanf("%d", &id);

    index = findStudent(id);

    if(index == -1)
    {
        printf("Student not found!\n");
        pressContinue();
        return;
    }

    printf("\nStudent Found!\n");
    printf("ID: %d\n", stu[index].id);
    printf("Name: %s\n", stu[index].name);
    printf("Department: %s\n", stu[index].dept);
    printf("Semester: %s\n", stu[index].semester);
    printf("CGPA: %.2f\n", stu[index].cgpa);
    printf("Status: %s\n", stu[index].status);
    pressContinue();
}

void deleteStudent()
{
    system("cls");
    int id, index, i;

    printf("Enter Student ID: ");
    scanf("%d", &id);

    index = findStudent(id);

    if(index == -1)
    {
        printf("Student not found!\n");
        pressContinue();
        return;
    }

    for(i = index; i < totalStudents - 1; i++)
    {
        stu[i] = stu[i + 1];
        strcpy(feeStatus[i], feeStatus[i + 1]);
    }

    totalStudents--;

    saveData();
    saveFees();

    printf("Student deleted successfully!\n");
    pressContinue();
}

void studentLogin()
{
    int inputId;
    int index;
    char inputPass[30];

    printf("\n===== Student Login =====\n");

    printf("ID: ");
    scanf("%d", &inputId);

    printf("Password: ");
    scanf("%29s", inputPass);

    index = findStudent(inputId);

    if(index != -1 &&
       strcmp(stu[index].password, inputPass) == 0)
    {
        currentIndex = index;

        printf("\nLogin Successful!\n");

        studentPanel();
    }
    else
    {
        printf("\nWrong ID or Password!\n");
    }
}

void showFacultyList()
{
    system("cls");
    int i, choice;
    printf("\n===== FACULTY SELECTION =====\n");
    for(i = 0; i < facultyCount; i++)
        printf("%d. %s [%s] - %s\n", i + 1, facultyName[i], facultyID[i], facultyDepartment[i]);
    printf("0. Back\nEnter choice: ");
    scanf("%d", &choice);
    if(choice >= 1 && choice <= facultyCount) selectedFaculty = choice - 1;
    else selectedFaculty = -1;
}

void exiting()
{
    char ch;

    printf("\nAre you sure to exit? (Y/N): ");
    scanf(" %c", &ch);

    if(ch == 'Y' || ch == 'y')
    {
        saveData();
        printf("\nThank you for using Student Management System!\n");
        exit(0);
    }
}

void pressContinue()
{
    int ch;

    while((ch = getchar()) != '\n' && ch != EOF);

    printf("\nPress Enter to continue...");
    getchar();
}

void headdash()
{
    printf("================================================\n");
}

void loadData()
{
    FILE *fp;
    char line[100];
    int i, j;
    int newFormat = 0;

    fp = fopen("students.txt", "r");

    if(fp == NULL)
    {
        totalStudents = 0;
        return;
    }

    if(fgets(line, sizeof(line), fp) == NULL)
    {
        fclose(fp);
        totalStudents = 0;
        return;
    }

    if(strncmp(line, "V2|", 3) == 0)
    {
        newFormat = 1;
        totalStudents = atoi(line + 3);
    }
    else
        totalStudents = atoi(line);

    if(totalStudents > MAX_STUDENT)
        totalStudents = MAX_STUDENT;
    if(totalStudents < 0)
        totalStudents = 0;

    for(i = 0; i < totalStudents; i++)
    {
        fgets(line, sizeof(line), fp);
        stu[i].id = atoi(line);

        fgets(stu[i].name, sizeof(stu[i].name), fp);
        stu[i].name[strcspn(stu[i].name, "\n")] = '\0';

        fgets(stu[i].dept, sizeof(stu[i].dept), fp);
        stu[i].dept[strcspn(stu[i].dept, "\n")] = '\0';

        fgets(stu[i].semester, sizeof(stu[i].semester), fp);
        stu[i].semester[strcspn(stu[i].semester, "\n")] = '\0';

        fgets(line, sizeof(line), fp);
        stu[i].cgpa = atof(line);

        fgets(stu[i].status, sizeof(stu[i].status), fp);
        stu[i].status[strcspn(stu[i].status, "\n")] = '\0';

        fgets(stu[i].password, sizeof(stu[i].password), fp);
        stu[i].password[strcspn(stu[i].password, "\n")] = '\0';

        fgets(line, sizeof(line), fp);
        stu[i].courseCount = atoi(line);
        if(stu[i].courseCount > MAX_COURSE)
            stu[i].courseCount = MAX_COURSE;
        if(stu[i].courseCount < 0)
            stu[i].courseCount = 0;

        for(j = 0; j < stu[i].courseCount; j++)
        {
            fgets(stu[i].course[j].name, 50, fp);
            stu[i].course[j].name[strcspn(stu[i].course[j].name, "\n")] = '\0';

            fgets(line, sizeof(line), fp);
            stu[i].course[j].totalClass = atoi(line);

            fgets(stu[i].course[j].attendance, MAX_DAYS + 1, fp);
            stu[i].course[j].attendance[strcspn(stu[i].course[j].attendance, "\n")] = '\0';

            fgets(line, sizeof(line), fp);
            stu[i].course[j].presentClass = atoi(line);

            if(!newFormat)
            {
                /* Read old embedded marks once, then marks.txt becomes the separate source. */
                fgets(line, sizeof(line), fp);
                stu[i].course[j].quiz = atof(line);
                fgets(line, sizeof(line), fp);
                stu[i].course[j].mid = atof(line);
                fgets(line, sizeof(line), fp);
                stu[i].course[j].final = atof(line);
                fgets(line, sizeof(line), fp);
                stu[i].course[j].grade = line[0];
            }
            else
            {
                stu[i].course[j].quiz = 0;
                stu[i].course[j].mid = 0;
                stu[i].course[j].final = 0;
                stu[i].course[j].grade = 'N';
            }
        }
    }

    fclose(fp);
}

void saveData()
{
    FILE *fp;
    int i, j;

    fp = fopen("students.txt", "w");

    if(fp == NULL)
    {
        printf("File saving failed!\n");
        return;
    }

    fprintf(fp, "V2|%d\n", totalStudents);

    for(i = 0; i < totalStudents; i++)
    {
        fprintf(fp, "%d\n", stu[i].id);
        fprintf(fp, "%s\n", stu[i].name);
        fprintf(fp, "%s\n", stu[i].dept);
        fprintf(fp, "%s\n", stu[i].semester);
        fprintf(fp, "%.2f\n", stu[i].cgpa);
        fprintf(fp, "%s\n", stu[i].status);
        fprintf(fp, "%s\n", stu[i].password);
        fprintf(fp, "%d\n", stu[i].courseCount);

        for(j = 0; j < stu[i].courseCount; j++)
        {
            fprintf(fp, "%s\n", stu[i].course[j].name);
            fprintf(fp, "%d\n", stu[i].course[j].totalClass);

            if(stu[i].course[j].totalClass > 0)
                fprintf(fp, "%s\n", stu[i].course[j].attendance);
            else
                fprintf(fp, "-\n");

            fprintf(fp, "%d\n", stu[i].course[j].presentClass);
        }
    }

    fclose(fp);
    saveMarks();
    saveFees();
}

int findStudent(int id)
{
    int i;

    for(i = 0; i < totalStudents; i++)
    {
        if(stu[i].id == id)
            return i;
    }

    return -1;
}

// ========================================================
// GROUP MEMBER 2: STUDENT MODULE
//Liu's Part
// ========================================================
void loadMarks()
{
    FILE *fp = fopen("marks.txt", "r");
    char row[MAX_LINE];
    int id, i, j;
    char courseName[50];
    float quiz, mid, finalMarks;
    char grade;

    if(fp == NULL)
    {
        saveMarks();
        return;
    }

    while(fgets(row, sizeof(row), fp))
    {
        if(sscanf(row, "%d|%49[^|]|%f|%f|%f|%c",
                  &id, courseName, &quiz, &mid, &finalMarks, &grade) == 6)
        {
            for(i = 0; i < totalStudents; i++)
            {
                if(stu[i].id == id)
                {
                    for(j = 0; j < stu[i].courseCount; j++)
                    {
                        if(strcmp(stu[i].course[j].name, courseName) == 0)
                        {
                            stu[i].course[j].quiz = quiz;
                            stu[i].course[j].mid = mid;
                            stu[i].course[j].final = finalMarks;
                            stu[i].course[j].grade = grade;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }

    fclose(fp);
}

void saveMarks()
{
    FILE *fp = fopen("marks.txt", "w");
    int i, j;

    if(fp == NULL)
    {
        printf("Could not save marks.txt!\n");
        return;
    }

    for(i = 0; i < totalStudents; i++)
    {
        for(j = 0; j < stu[i].courseCount; j++)
        {
            fprintf(fp, "%d|%s|%.2f|%.2f|%.2f|%c\n",
                    stu[i].id,
                    stu[i].course[j].name,
                    stu[i].course[j].quiz,
                    stu[i].course[j].mid,
                    stu[i].course[j].final,
                    stu[i].course[j].grade);
        }
    }

    fclose(fp);
}

void loadFees()
{
    FILE *fp = fopen("fees.txt", "r");
    char row[MAX_LINE];
    int id, i;
    char status[30];

    for(i = 0; i < totalStudents; i++)
        strcpy(feeStatus[i], "Unpaid");

    if(fp == NULL)
    {
        saveFees();
        return;
    }

    while(fgets(row, sizeof(row), fp))
    {
        if(sscanf(row, "%d|%29[^\r\n]", &id, status) == 2)
        {
            for(i = 0; i < totalStudents; i++)
            {
                if(stu[i].id == id)
                {
                    strcpy(feeStatus[i], status);
                    break;
                }
            }
        }
    }

    fclose(fp);
}

void saveFees()
{
    FILE *fp = fopen("fees.txt", "w");
    int i;

    if(fp == NULL)
    {
        printf("Could not save fees.txt!\n");
        return;
    }

    for(i = 0; i < totalStudents; i++)
        fprintf(fp, "%d|%s\n", stu[i].id, feeStatus[i]);

    fclose(fp);
}

void studentPanel()
{
    int choice;

    while(1)
    {
        system("cls");
        printf("\n===== STUDENT PANEL =====\n");

        printf("1. Dashboard\n");
        printf("2. Courses\n");
        printf("3. View Attendance\n");
        printf("4. Pay Fees\n");
        printf("5. View Profile\n");
        printf("0. Logout\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                dashboard();
                break;

            case 2:
                viewCourses();
                break;

            case 3:
                viewAttendance();
                break;

            case 4:
                payFees();
                break;

            case 5:
                viewProfile();
                break;

            case 0:
                logout();
                return;

            default:
                printf("Invalid choice!\n");
        }
    }
}

void dashboard()
{
    system("cls");
    int i;
    int totalPresent = 0;
    int totalClass = 0;
    float attendance;

    struct Student s = stu[currentIndex];

    for(i = 0; i < s.courseCount; i++)
    {
        totalPresent += s.course[i].presentClass;
        totalClass += s.course[i].totalClass;
    }

    if(totalClass > 0)
        attendance = (float)totalPresent / totalClass * 100;
    else
        attendance = 0;

    printf("\n===== STUDENT DASHBOARD =====\n");

    printf("ID: %d\n", s.id);
    printf("Name: %s\n", s.name);
    printf("Department: %s\n", s.dept);
    printf("Semester: %s\n", s.semester);
    printf("CGPA: %.2f\n", s.cgpa);
    printf("Status: %s\n", s.status);

    printf("\nTotal Courses: %d\n", s.courseCount);
    printf("Attendance: %.2f%%\n", attendance);

    if(s.cgpa >= 3.00 && strcmp(s.status, "Active") == 0)
        printf("Result: Good Standing\n");
    else
        printf("Result: Not Good Standing\n");

    pressContinue();
}

void viewCourses()
{
    system("cls");
    int i;

    printf("\n===== MY COURSES =====\n");

    for(i = 0; i < stu[currentIndex].courseCount; i++)
    {
        printf("%d. %s\n",
               i + 1,
               stu[currentIndex].course[i].name);
    }

    pressContinue();
}

void viewAttendance()
{
    system("cls");
    int choice;
    int i;
    float attendance;

    struct Course selected;

    while(1)
    {
        printf("\n===== VIEW ATTENDANCE =====\n");

        for(i = 0; i < stu[currentIndex].courseCount; i++)
        {
            printf("%d. %s\n",
                   i + 1,
                   stu[currentIndex].course[i].name);
        }

        printf("0. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice == 0)
            return;

        if(choice < 1 ||
           choice > stu[currentIndex].courseCount)
        {
            printf("Invalid choice!\n");
            continue;
        }

        selected = stu[currentIndex].course[choice - 1];

        if(selected.totalClass > 0)
            attendance = (float)selected.presentClass /
                         selected.totalClass * 100;
        else
            attendance = 0;

        printf("\nCourse: %s\n", selected.name);

        printf("Records (P = Present, A = Absent)\n");

        for(i = 0; i < selected.totalClass; i++)
        {
            printf("%c  ", selected.attendance[i]);

            if((i + 1) % 7 == 0)
                printf("\n");
        }

        printf("\nTotal Classes: %d\n", selected.totalClass);
        printf("Present: %d\n", selected.presentClass);
        printf("Absent: %d\n",
               selected.totalClass - selected.presentClass);

        printf("Attendance: %.2f%%\n", attendance);

        pressContinue();
    }
}

void payFees()
{
    system("cls");
    printf("\n===== PAY FEES =====\n");
    printf("Fee status: %s\n", feeStatus[currentIndex]);

    pressContinue();
}

void viewProfile()
{
    system("cls");
    printf("\n===== MY PROFILE =====\n");

    printf("ID: %d\n", stu[currentIndex].id);
    printf("Name: %s\n", stu[currentIndex].name);
    printf("Department: %s\n", stu[currentIndex].dept);
    printf("Semester: %s\n", stu[currentIndex].semester);
    printf("CGPA: %.2f\n", stu[currentIndex].cgpa);
    printf("Status: %s\n", stu[currentIndex].status);

    pressContinue();
}

void logout()
{
    currentIndex = -1;

    printf("\nLogged out successfully!\n");
}

// ========================================================
// GROUP MEMBER 3: FACULTY MODULE
//Mitul's Part...........
// ========================================================

void facultyPanel()
{
    int choice;

    while(1)
    {
        system("cls");
        printf("\n===== FACULTY PANEL =====\n");
        printf("Faculty: %s [%s]\n", facultyName[selectedFaculty], facultyID[selectedFaculty]);
        printf("\n1. Dashboard");
        printf("\n2. Take Attendance");
        printf("\n3. View Students");
        printf("\n4. Search Student");
        printf("\n5. Enter Marks and Grades");
        printf("\n6. View Attendance File");
        printf("\n7. Profile");
        printf("\n0. Back to Main Menu");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1: facultyDashboard(); break;
            case 2: takeAttendance(); break;
            case 3:
            {
                int indexes[MAX_COURSES], count, i, c;
                count = getFacultyCourses(selectedFaculty, indexes);
                if(count == 0) { printf("No courses assigned in courses.txt!\n"); break; }
                for(i = 0; i < count; i++)
                    printf("%d. %s - %s\n", i + 1, facultyCourseCode[indexes[i]], facultyCourseTitle[indexes[i]]);
                printf("Select course: "); scanf("%d", &c);
                if(c >= 1 && c <= count) showStudents(facultyCourseCode[indexes[c - 1]]);
                break;
            }
            case 4: viewStudent(); break;
            case 5: enterMarks(); break;
            case 6: viewAttendanceFile(); pressContinue(); break;
            case 7: profileSettings(); break;
            case 0: selectedFaculty = -1; return;
            default: printf("Invalid choice!\n");
        }
    }
}

void facultyDashboard()
{
    system("cls");
    int indexes[MAX_COURSES], count, i;
    printf("\n===== FACULTY DASHBOARD =====\n");
    printf("Faculty Name: %s\n", facultyName[selectedFaculty]);
    printf("Faculty ID: %s\n", facultyID[selectedFaculty]);
    printf("Department: %s\n", facultyDepartment[selectedFaculty]);
    count = getFacultyCourses(selectedFaculty, indexes);
    printf("Total Assigned Courses: %d\n", count);
    for(i = 0; i < count; i++)
        printf("%d. %s - %s\n", i + 1, facultyCourseCode[indexes[i]], facultyCourseTitle[indexes[i]]);
    pressContinue();
}

int getFacultyCourses(int facultyIndex, int indexes[])
{
    int i, count = 0;
    for(i = 0; i < courseCount; i++)
        if(strcmp(facultyCourseID[i], facultyID[facultyIndex]) == 0)
            indexes[count++] = i;
    return count;
}

int findStudentCourse(int studentIndex, const char code[], const char title[])
{
    int i;
    for(i = 0; i < stu[studentIndex].courseCount; i++)
        if(strcmp(stu[studentIndex].course[i].name, code) == 0 ||
           strcmp(stu[studentIndex].course[i].name, title) == 0)
            return i;
    return -1;
}

void showStudents(const char courseCode[])
{
    int i, j, found = 0;
    printf("\n===== STUDENTS IN %s =====\n", courseCode);
    for(i = 0; i < totalStudents; i++)
        for(j = 0; j < stu[i].courseCount; j++)
            if(strcmp(stu[i].course[j].name, courseCode) == 0)
            {
                printf("ID: %d | Name: %s | Department: %s\n", stu[i].id, stu[i].name, stu[i].dept);
                found = 1;
            }
    if(!found) printf("No students found for this course.\n");
}

int selectCourse(int index)
{
    int i, choice;

    if(index < 0 || index >= totalStudents)
        return -1;

    printf("\n===== SELECT COURSE =====\n");

    for(i = 0; i < stu[index].courseCount; i++)
    {
        printf("%d. %s\n",
               i + 1,
               stu[index].course[i].name);
    }

    printf("0. Back\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > stu[index].courseCount)
        return -1;

    return choice - 1;
}

void takeAttendance()
{
    system("cls");
    int indexes[MAX_COURSES], count, choice, courseIndex;
    int i, j, present, studentCourse, found = 0;
    char dateText[30];
    FILE *fp;

    count = getFacultyCourses(selectedFaculty, indexes);
    if(count == 0) { printf("No courses found for this faculty!\n"); return; }
    printf("\n===== ASSIGNED COURSES =====\n");
    for(i = 0; i < count; i++)
        printf("%d. %s - %s\n", i + 1, facultyCourseCode[indexes[i]], facultyCourseTitle[indexes[i]]);
    printf("Select course number: ");
    scanf("%d", &choice);
    if(choice < 1 || choice > count) return;
    courseIndex = indexes[choice - 1];
    printf("Enter date (DD-MM-YYYY): ");
    scanf("%29s", dateText);
    fp = fopen("attendance.txt", "a");
    if(fp == NULL) { printf("Could not open attendance.txt!\n"); return; }
    fprintf(fp, "\nFaculty: %s | Date: %s | Course: %s\n", facultyName[selectedFaculty], dateText, facultyCourseCode[courseIndex]);

    for(i = 0; i < totalStudents; i++)
    {
        studentCourse = findStudentCourse(i, facultyCourseCode[courseIndex], facultyCourseTitle[courseIndex]);
        if(studentCourse == -1) continue;
        found = 1;
        if(stu[i].course[studentCourse].totalClass >= MAX_DAYS) { printf("%s: attendance limit reached.\n", stu[i].name); continue; }
        printf("%s (ID: %d) - 1 Present / 0 Absent: ", stu[i].name, stu[i].id);
        scanf("%d", &present);
        if(present != 0 && present != 1) { printf("Invalid input. Skipped.\n"); continue; }
        j = stu[i].course[studentCourse].totalClass;
        stu[i].course[studentCourse].attendance[j] = present ? 'P' : 'A';
        stu[i].course[studentCourse].totalClass++;
        stu[i].course[studentCourse].attendance[stu[i].course[studentCourse].totalClass] = '\0';
        if(present) stu[i].course[studentCourse].presentClass++;
        fprintf(fp, "ID: %d | Name: %s | Status: %s\n", stu[i].id, stu[i].name, present ? "Present" : "Absent");
    }
    if(!found) fprintf(fp, "No students registered for this course.\n");
    fprintf(fp, "-----------------------------------------\n");
    fclose(fp);
    saveData();
    printf("Attendance saved successfully!\n");
}

void calculateGrade(int index, int courseIndex)
{
    float average;

    average = (stu[index].course[courseIndex].quiz +
               stu[index].course[courseIndex].mid +
               stu[index].course[courseIndex].final) / 3;

    if(average >= 80)
        stu[index].course[courseIndex].grade = 'A';
    else if(average >= 70)
        stu[index].course[courseIndex].grade = 'B';
    else if(average >= 60)
        stu[index].course[courseIndex].grade = 'C';
    else if(average >= 50)
        stu[index].course[courseIndex].grade = 'D';
    else
        stu[index].course[courseIndex].grade = 'F';
}

void enterMarks()
{
    system("cls");
    int indexes[MAX_COURSES], count, choice, courseIndex;
    int i, studentCourse, found = 0;
    float quiz, mid, finalMarks;
    count = getFacultyCourses(selectedFaculty, indexes);
    if(count == 0) { printf("No courses found for this faculty!\n"); return; }
    printf("\n===== ASSIGNED COURSES =====\n");
    for(i = 0; i < count; i++)
        printf("%d. %s - %s\n", i + 1, facultyCourseCode[indexes[i]], facultyCourseTitle[indexes[i]]);
    printf("Select course number: ");
    scanf("%d", &choice);
    if(choice < 1 || choice > count) return;
    courseIndex = indexes[choice - 1];
    for(i = 0; i < totalStudents; i++)
    {
        studentCourse = findStudentCourse(i, facultyCourseCode[courseIndex], facultyCourseTitle[courseIndex]);
        if(studentCourse == -1) continue;
        found = 1;
        printf("\nStudent: %s | ID: %d\n", stu[i].name, stu[i].id);
        printf("Enter Quiz Marks (0-100): "); scanf("%f", &quiz);
        printf("Enter Mid Marks (0-100): "); scanf("%f", &mid);
        printf("Enter Final Marks (0-100): "); scanf("%f", &finalMarks);
        if(quiz < 0 || quiz > 100 || mid < 0 || mid > 100 || finalMarks < 0 || finalMarks > 100)
        { printf("Invalid marks. Student skipped.\n"); continue; }
        stu[i].course[studentCourse].quiz = quiz;
        stu[i].course[studentCourse].mid = mid;
        stu[i].course[studentCourse].final = finalMarks;
        calculateGrade(i, studentCourse);
        printf("Grade: %c\n", stu[i].course[studentCourse].grade);
    }
    if(!found) printf("No students registered for this course.\n");
    saveData();
    printf("\nMarks saved successfully!\n");
}

void viewStudent()
{
    system("cls");
    int id;
    int index;
    int i;

    printf("\n===== VIEW STUDENT =====\n");

    printf("Enter Student ID: ");
    scanf("%d", &id);

    index = findStudent(id);

    if(index == -1)
    {
        printf("Student not found!\n");
        return;
    }

    printf("\nID: %d\n", stu[index].id);
    printf("Name: %s\n", stu[index].name);
    printf("Department: %s\n", stu[index].dept);

    for(i = 0; i < stu[index].courseCount; i++)
    {
        printf("\nCourse: %s\n", stu[index].course[i].name);

        printf("Attendance: %d/%d\n",
               stu[index].course[i].presentClass,
               stu[index].course[i].totalClass);

        printf("Quiz: %.2f\n", stu[index].course[i].quiz);
        printf("Mid: %.2f\n", stu[index].course[i].mid);
        printf("Final: %.2f\n", stu[index].course[i].final);
        printf("Grade: %c\n", stu[index].course[i].grade);
    }

    pressContinue();
}

void viewAttendanceFile()
{
    system("cls");
    FILE *fp = fopen("attendance.txt", "r");
    char row[MAX_LINE];
    if(fp == NULL) { printf("No attendance file found yet.\n"); return; }
    while(fgets(row, sizeof(row), fp)) printf("%s", row);
    fclose(fp);
}

void profileSettings()
{
    system("cls");
    printf("\n===== FACULTY PROFILE =====\n");
    printf("Faculty Name: %s\n", facultyName[selectedFaculty]);
    printf("Faculty ID: %s\n", facultyID[selectedFaculty]);
    printf("Department: %s\n", facultyDepartment[selectedFaculty]);
    pressContinue();
}

int loadFaculties()
{
    FILE *fp = fopen("faculty.txt", "r");
    char row[MAX_LINE];
    facultyCount = 0;

    // faculty.txt missing: create it once with sample data
    if(fp == NULL)
    {
        fp = fopen("faculty.txt", "w");
        if(fp == NULL) return 0;
        fprintf(fp, "LIZN|Lazina Ibnat Zaman|CSE|1111\n");
        fprintf(fp, "AHRF|Ariha Arif|CSE|2222\n");
        fprintf(fp, "NRO|Nusrat Zahan Rouf|CSE|3333\n");
        fprintf(fp, "MSRB|Dr. Mohammad Shifat-E-Rabbi|CSE|4444\n");
        fclose(fp);
        fp = fopen("faculty.txt", "r");
        if(fp == NULL) return 0;
    }

    while(fgets(row, sizeof(row), fp) && facultyCount < MAX_FACULTIES)
    {
        if(sscanf(row, "%29[^|]|%99[^|]|%99[^|]|%49[^\r\n]",
                  facultyID[facultyCount], facultyName[facultyCount],
                  facultyDepartment[facultyCount], facultyPassword[facultyCount]) == 4)
            facultyCount++;
    }
    fclose(fp);
    return facultyCount;
}

int loadCourses()
{
    FILE *fp = fopen("courses.txt", "r");
    char row[MAX_LINE];
    courseCount = 0;

    // courses.txt missing: create it once with sample course assignment
    if(fp == NULL)
    {
        fp = fopen("courses.txt", "w");
        if(fp == NULL) return 0;
        fprintf(fp, "LIZN|CSE101|Programming Language\n");
        fprintf(fp, "AHRF|CSE102|Data Structures\n");
        fprintf(fp, "NRO|MAT101|Calculus\n");
        fprintf(fp, "MSRB|PHY101|Physics\n");
        fclose(fp);
        fp = fopen("courses.txt", "r");
        if(fp == NULL) return 0;
    }

    while(fgets(row, sizeof(row), fp) && courseCount < MAX_COURSES)
    {
        if(sscanf(row, "%29[^|]|%49[^|]|%119[^\r\n]",
                  facultyCourseID[courseCount], facultyCourseCode[courseCount],
                  facultyCourseTitle[courseCount]) == 3)
            courseCount++;
    }
    fclose(fp);
    return courseCount;
}

