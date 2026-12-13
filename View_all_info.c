int view_all_info()
{
    int choice;
    printf("1.View all student\n");
    printf("2.View all Faculty\n");
    printf("0.Back\n");
    printf("\n\n\nEnter Your choice : ");
    scanf("%d",&choice);
    if(choice==1)
    {
    FILE *fileofstudent=fopen("student_info.txt", "r");
    char line[100];

    if(fileofstudent == NULL)
    {
        printf("File not found!\n");
        return 0;
    }

    while(fgets(line,100, fileofstudent) != NULL)
    {
        printf("%s", line);
    }

    fclose(fileofstudent);
}
else if(choice==2)
    {
    FILE *fileoffaculty=fopen("faculty_info.txt", "r");
    char line[100];

    if(fileoffaculty == NULL)
    {
        printf("File not found!\n");
        return 0;
    }

    while(fgets(line,100, fileoffaculty) != NULL)
    {
        printf("%s", line);
    }

    fclose(fileoffaculty);
}
else if(choice==0)
{
    system("cls");
    admin_panel();
}
}
