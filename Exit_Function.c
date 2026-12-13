void exiting()
{
    again:
    char ch;
    printf("\nAre you sure to exit?(Y/N):");
    scanf(" %c",&ch);
    if(ch=='Y' || ch=='y')
    {
        for(int i=5;i>0;i--)
        {
            printf("\r Exiting in :%ds",i);
            fflush(stdout);
            Sleep(1000);//Delay for 1 sec.

        }
        exit(0);
    }
    else if(ch=='n' || ch=='N')
    {
        printf("Continue......");
        return;
    }
    else{
        printf("\nPlease Enter Y/N");
        goto again;
    }
};
