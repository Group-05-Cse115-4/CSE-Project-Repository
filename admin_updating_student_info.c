void update_student()
{
    FILE *file, *temp;

    int id, age, search_id;
    int found = 0;

    float cgpa;

    char name[20], department[15];

    file = fopen("student_info.txt", "r");

    if(file == NULL)
    {
        printf("File not found!\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    if(temp == NULL)
    {
        printf("Temporary file could not open!\n");
        fclose(file);
        return;
    }

    printf("Enter Student ID to update: ");
    scanf("%d", &search_id);

    while(fscanf(file, "%d %19s %d %14s %f",
                 &id, name, &age, department, &cgpa) == 5)
    {
        if(id == search_id)
        {
            printf("\nStudent Found!\n");

            printf("Enter New Name: ");
            scanf("%19s", name);

            printf("Enter New Age: ");
            scanf("%d", &age);

            printf("Enter New Department: ");
            scanf("%14s", department);

            printf("Enter New CGPA: ");
            scanf("%f", &cgpa);

            found = 1;
        }

        fprintf(temp, "%d %s %d %s %.2f\n",
                id, name, age, department, cgpa);
    }

    fclose(file);
    fclose(temp);

    if(found == 0)
    {
        printf("\nStudent Not Found!\n");
        remove("temp.txt");
    }
    else
    {
        remove("student_info.txt");

        if(rename("temp.txt", "student_info.txt") == 0)
        {
            printf("\nStudent Information Updated Successfully!\n");
        }
        else
        {
            printf("\nFile replacement failed!\n");
        }
    }
}
