void viewAllStudents()                   ////define a function ,whose function is to view all students. void: this function does not return a result.
{
    printf("\n--- All Students ---\n");
    printf("--------------------------------\n");
    printf("ID\tName\t\tDept\n");             //print the table header. \t: a tab character, used to separate id,name,dept to form the table title.

    for(int i=0;i<totalStudents;i++)          //loop. The variable i starts from 0,the loop continues as long as i is less than the total number of students. Each student is read one by one.
    {
        printf("%d\t%s\t\t%s\n", student[i].id, student[i].name, student[i].dept);
        }                                                            //the loop is over and all the students have finished printing.
        printf("\nPress any key to continue...");            //press the prompt button to return to the menu.
        getchar();                        // //read characters. the purpose is to handle the line breaks left by the input, make the program pause to wait for a key press , and prevent the interface from flashing and jumping back to the menu.
        getchar();
}
