void addNewStudent()                       //define a function ,  void: this function does not return a result
{
    printf("\n--- Add New Student ---\n");                                //print the title, start a new line,and display the interface for adding students.
    if(totalStudents>=MAX_STUDENT)                           //judgment condition, if it is true,print list is full(carry out interception,can not store).  why use = :  eg: total=100,the code will continue to attempt to add more elements,intending to use "struct[100]". However, the array only goes up to index 99,which is an array out-of-bounds error
    {
        printf("The list of students is full!\n ");
        return;                                                                    // return: immediately terminate this function and do not proceed further.
    }
    printf("Enter Student ID: ");
    scanf("%d", &struct[totalStudents].id);                        //read the input integer number and store it in the "id" field of the current vacant students. &:is used for address retrieval.
    printf("Enter name: ");
    scanf(" %[^\n]", struct[totalStudents].name);           //read an entire line of names,which can contain spaces . The preceding spaces are used to consume any remaining line breaks.  stu[] is a character array(it is itself the starting address) and no ampersand(&) needs to be added.
    printf("Enter Department: ");
    scanf("%s", struct[totalStudents].dept);               //read the dept string (without any spaces) and store it in this student's dept field.

    struct[totalStudents].cprog = 0;                         //has not yet had results entered. Initialize the scores for the 3 courses to 0 to prevent them from being random or incorrect values.
    struct[totalStudents].math = 0;
    struct[totalStudents].english = 0;
    totalStudents++;                                          //the total number of students increases by one. the next addition will be stored in the next position of the array.

    printf("\nStudent added successfull!\n");
    printf("Press any key to continue...");
    gatchar();                                                       //read characters. the purpose is to handle the line breaks left by the input, make the program pause to wait for a key press , and prevent the interface from flashing and jumping back to the menu.
    gatchar();
}

