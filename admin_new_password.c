void change_admin_info()
{
    char old_username[30], old_password[50];
    char new_username[30], new_password[50];
    char username[30], password[50];

    FILE *file = fopen("admin_login_info.txt", "r");

    if(file == NULL)
    {
        printf("File not found!\n");
        return;
    }

    fscanf(file, "%29s %49s", &username, &password);
    fclose(file);

    printf("Enter Current Username: ");
    scanf("%29s", old_username);

    printf("Enter Current Password: ");
    scanf("%49s", old_password);

    if(strcmp(old_username, username) == 0 &&
       strcmp(old_password, password) == 0)
    {
        printf("Enter New Username: ");
        scanf("%29s", new_username);

        printf("Enter New Password: ");
        scanf("%49s", new_password);

        file = fopen("admin_login_info.txt", "w");

        if(file == NULL)
        {
            printf("File opening failed!\n");
            return;
        }

        fprintf(file, "%s %s", new_username, new_password);
        fclose(file);

        printf("Admin information updated successfully!\n");
    }
    else
    {
        printf("Incorrect username or password!\n");
    }
}
