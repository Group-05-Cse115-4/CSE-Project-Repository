#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define MAX_STUDENT 100
#define MAX_COURSE 10
#define MAX_DAYS 30
struct Course
{
    char name[50];
    char attendance[MAX_DAYS];
    int totalClass;
    int presentClass;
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
struct Student stu[MAX_STUDENT];
int totalStudents = 0;
int currentIndex = -1;
void loadData()
{
    FILE *fp;
    int i, j, k;
    fp = fopen("students.txt", "r");
    if(fp==NULL)
    {
        printf("Cannot open students.txt\n");
        return;
    }
    fscanf(fp, "%d", &totalStudents);
    for(i=0;i<totalStudents;i++)
    {
        fscanf(fp, "%d", &stu[i].id);
        fscanf(fp, "%*[^\n]");
        fgetc(fp);
        fscanf(fp, "%[^\n]", stu[i].name);
        fgetc(fp);
        fscanf(fp, "%s", stu[i].dept);
        fscanf(fp, "%s", stu[i].semester);
        fscanf(fp, "%f", &stu[i].cgpa);
        fscanf(fp, "%s", stu[i].status);
        fscanf(fp, "%s", stu[i].password);
        fscanf(fp, "%d", &stu[i].courseCount);
        fscanf(fp, "%*[^\n]");
        fgetc(fp);
        for(j=0;j<stu[i].courseCount;j++){
            fscanf(fp, "%s", stu[i].course[j].name);
            fscanf(fp, "%d", &stu[i].course[j].totalClass);
            stu[i].course[j].presentClass = 0;
            for(k=0;k<stu[i].course[j].totalClass;k++){
                fscanf(fp, " %c", &stu[i].course[j].attendance[k]);
                if(stu[i].course[j].attendance[k]=='P'){
                    stu[i].course[j].presentClass++;
                }
            }
            fscanf(fp, "%*[^\n]");
            fgetc(fp);
        }
    }
    fclose(fp);
}
void dashboard()
{
    struct Student s = stu[currentIndex];
    int i;
    int totalPresent = 0;
    int totalClass = 0;
    float attendance;
    for(i=0;i<s.courseCount;i++){
            totalPresent += s.course[i].presentClass;
            totalClass += s.course[i].totalClass;
        }
        if(totalClass>0){
            attendance = (float)totalPresent / totalClass * 100;
        }
    else{
        attendance = 0;
    }
    printf("\n===== University Student Management System =====\n");
    printf("ID\t: %d\n", s.id);
    printf("Name\t: %s\n", s.name);
    printf("Department\t: %s\n", s.dept);
    printf("Semester\t: %s\n", s.semester);
    printf("CGPA\t: %.2f\n", s.cgpa);
    printf("Status\t: %s\n", s.status);
    printf("\n===== Quick Info =====\n");
    printf("Total Courses\t: %d\n", s.courseCount);
    printf("Attendance\t: %.0f%%\n", attendance);

    if(s.cgpa>=3.00&&strcmp(s.status, "Active")==0){
        printf("Result\t: Good Standing\n");
    }
    else{
        printf("Result\t: Not good standing\n");
    }
    printf("\nPress any key to return to main menu...");
    getchar();
    getchar();
}
void viewCourses()
{
    int i;
    int choice;
    while(1){
        system("cls");
        printf("\n===== My Courses =====\n");
        for(i=0;i<stu[currentIndex].courseCount;i++){
            printf("%d. %s\n", i+1, stu[currentIndex].course[i].name);
        }
    printf("0. Back\n");
    printf("Enter choice: ");
    scanf("%d", &choice);
    if(choice==0){
        break;
    }
    if(choice<1||choice>stu[currentIndex].courseCount){
        printf("Invalid choice\n");
        continue;
    }
    else{
        printf("\nCourse: %s\n", stu[currentIndex].course[choice-1].name);
    }
    printf("\nPress any key to continue...");
    getchar();
    getchar();
    }
}
void viewAttendance()
{
    int i;
    int choice;
    struct Course selected;
    float attendance;
    while(1){
        printf("\n===== View Attendance =====\n");
        for(i=0;i<stu[currentIndex].courseCount;i++){
            printf("%d. %s\n", i+1, stu[currentIndex].course[i].name);
        }
        printf("0. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        if(choice==0){
            break;
        }
        if(choice<1||choice>stu[currentIndex].courseCount){
            printf("Invalid choice\n");
            continue;
        }
        selected = stu[currentIndex].course[choice-1];
        if(selected.totalClass>0){
            attendance = (float)selected.presentClass / selected.totalClass * 100;
        }
        else{
            attendance = 0;
        }

        printf("\n----- Attendance: %s -----\n", selected.name);
        printf("Records (P = Present, A = Absent): \n");
        for(i=0;i<selected.totalClass;i++){
            printf("%c  ", selected.attendance[i]);
        if((i+1)%7==0){
            printf("\n");
        }
    }
    printf("\n\nTotal Classes\t: %d\n", selected.totalClass);
    printf("Present\t: %d\n", selected.presentClass);
    printf("Absent\t: %d\n", selected.totalClass-selected.presentClass);
    printf("Attendance percentage: %.2f%%\n", attendance);
    printf("\nPress any key to continue...");
    getchar();
    getchar();
    }
}
void payFees()
{
    printf("\n===== Pay Fees =====\n");
    printf("Fee payment / clearance\n");
    printf("Fee status: Cleared\n");
    printf("\nPress any key to continue...");
    getchar();
    getchar();
}
void viewProfile()
{
    struct Student s = stu[currentIndex];
    printf("\n===== View Profile =====\n");
    printf("ID\t: %d\n", s.id);
    printf("Name\t: %s\n", s.name);
    printf("Department: %s\n", s.dept);
    printf("Semester: %s\n", s.semester);
    printf("CGPA\t: %.2f\n", s.cgpa);
    printf("Status\t: %s\n", s.status);
    printf("\nPress any key to continue...");
    getchar();
    getchar();
}
void logout()
{
    currentIndex = -1;
    printf("Logged out\n");
}
void studentPanel()
{
    int choice;
    while(1){
        printf("\n===== Student Panel =====\n");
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
            case 1: dashboard(); break;
            case 2: viewCourses(); break;
            case 3: viewAttendance(); break;
            case 4: payFees(); break;
            case 5: viewProfile(); break;
            case 0: logout(); return;
            default: printf("Invalid choice\n");
        }
    }
}
void studentLogin()
{
    int inputId;
    char inputPass[30];
    int i;
    int found = 0;
    printf("\n===== Student Login =====\n");
    printf("ID: ");
    scanf("%d", &inputId);
    printf("Password: ");
    scanf("%s", inputPass);
    for(i=0;i<totalStudents;i++){
        if(stu[i].id==inputId && strcmp(stu[i].password, inputPass)==0){
            currentIndex = i;
            found = 1;
            break;
        }
    }
    if(found==1){
        printf("Login successful\n");
        studentPanel();
    }
    else{
        printf("Wrong id or password\n");
    }
}
void mainMenu()
{
    int choice;
    while(1)
    {
        printf("\n===== Main Menu =====\n");
        printf("1. Student Login\n");
        printf("2. \n");
        printf("3. \n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        if(choice==1){
            studentLogin();
        }
        else if(choice==4){
            printf("Bye\n");
            break;
        }
        else{
            printf("Invalid choice\n");
        }
    }
}
int main()
{
    loadData();
    mainMenu();
    return 0;
}






