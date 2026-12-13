#include<stdio.h>
#include<string.h>
#include<stdlib.h>
void searchstudent()
{
    int choice;
    int age,id;
    int found=0;
    float cgpa,search_cgpa;
    char name[20],search_name[20],department[15],search_department[20];
    int search_id,search_age;
    FILE*fileofstudentinfo=fopen("student_info.txt","r");
    if(fileofstudentinfo==NULL)
    {
        printf("Server did not response\nTry again.....");
        return;
    }
    printf("How you want to search a student?\n");
    printf("1.By Name\n");
    printf("2.By Id\n");
    printf("3.By Age\n");
    printf("4.By Cgpa\n");
    printf("5.By Department\n");
    printf("0.Back\n");
    printf("\n\nEnter you choice : ");
    scanf("%d",&choice);
    getchar();
    if(choice==1)
    {
        printf("Enter the student name : ");
        fgets(search_name,20,stdin);
        search_name[strcspn(search_name,"\n")] = '\0';
        while(fscanf(fileofstudentinfo,"%d %19s %d %s %.2f",&id,name,&age,department,&cgpa)==5)
        {
            if(strcmp(search_name,name)==0)
            {
                 printf("\nStudent Found!\n");
            printf("ID         : %d\n", id);
            printf("Name       : %s\n", name);
            printf("Age        : %d\n", age);
            printf("Department : %s\n", department);
            printf("CGPS       : %.2f\n",cgpa);

                found++;
            }
        }
        fclose(fileofstudentinfo);
        if(found==0)
        {
            printf("No student Found\n");
        }
        else{
            printf("Total %d students match the results\n",found);
        }

    }
    else if(choice==2)
    {
        printf("Enter the student Id : ");
        scanf("%d",&search_id);
        while(fscanf(fileofstudentinfo,"%d %19s %d %s %.2f",&id,name,&age,department,&cgpa)==5)
        {
            if(search_id==id)
            {
                 printf("\nStudent Found!\n");
            printf("ID         : %d\n", id);
            printf("Name       : %s\n", name);
            printf("Age        : %d\n", age);
            printf("Department : %s\n", department);
            printf("CGPS       : %.2f\n",cgpa);

                found++;
            }
        }
        fclose(fileofstudentinfo);
        if(found==0)
        {
            printf("No student Found\n");
        }
        else{
            printf("Total %d students match the results\n",found);
        }

    }
else if(choice==3)
    {
        printf("Enter the student Age : ");
        scanf("%d",&search_age);
        while(fscanf(fileofstudentinfo,"%d %19s %d %s %.2f",&id,name,&age,department,&cgpa)==5)
        {
            if(search_age==age)
            {
                 printf("\nStudent Found!\n");
            printf("ID         : %d\n", id);
            printf("Name       : %s\n", name);
            printf("Age        : %d\n", age);
            printf("Department : %s\n", department);
            printf("CGPS       : %.2f\n",cgpa);

                found++;
            }
        }
        fclose(fileofstudentinfo);
        if(found==0)
        {
            printf("No student Found\n");
        }
        else{
            printf("Total %d students match the results\n",found);
        }

    }
    else if(choice==4)
    {
        printf("Enter the student CGPA : ");
        scanf("%f",&search_cgpa);
        while(fscanf(fileofstudentinfo,"%d %19s %d %s %.2f",&id,name,&age,department,&cgpa)==5)
        {
            if(search_cgpa==cgpa)
            {
                 printf("\nStudent Found!\n");
            printf("ID         : %d\n", id);
            printf("Name       : %s\n", name);
            printf("Age        : %d\n", age);
            printf("Department : %s\n", department);
            printf("CGPS       : %.2f\n",cgpa);

                found++;
            }
        }fclose(fileofstudentinfo);
        if(found==0)
        {
            printf("No student Found\n");
        }
        else{
            printf("Total %d students match the results\n",found);
        }

    }
     else if(choice==5)
    {
        printf("Enter the student Department : ");
        fgets(search_department,20,stdin);
        search_department[strcspn(search_department,"\n")] = '\0';
        while(fscanf(fileofstudentinfo,"%d %19s %d %s %.2f",&id,name,&age,department,&cgpa)==5)
        {
            if(strcmp(search_department,department)==0)
            {
                 printf("\nStudent Found!\n");
            printf("ID         : %d\n", id);
            printf("Name       : %s\n", name);
            printf("Age        : %d\n", age);
            printf("Department : %s\n", department);
            printf("CGPS       : %.2f\n",cgpa);

                found++;
            }
        }fclose(fileofstudentinfo);
        if(found==0)
        {
            printf("No student Found\n");
        }
        else{
            printf("Total %d students match the results\n",found);
        }

    }
     
    else if(choice==0)
    {
        fclose(fileofstudentinfo);
        system("cls");
        manage_student();
    }
    else{
        printf("\nInvalied Choice\n");
    }
   
    
    
}
