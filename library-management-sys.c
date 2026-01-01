
#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX_SIZE_USER_NAME 30
#define MAX_SIZE_PASSWORD  20
#define FILE_NAME  "pass.txt"
#define FILE_HEADER_SIZE  sizeof(sFileHeader)
void login();
void init();
void updatepassword();
void heading();
void menu();
void addbook();
void viewbook();
void searchbook();
void editbook();
void deletebook();
void help();
void exitt();
int main()
{

    //password()
    init();
    login();

}


int p;
struct book_info{
int id;
char name[100];
char author [100];
int quantity;
int rack;
};

struct book_info a;
FILE *file,*file2;



typedef struct
{
    char username[MAX_SIZE_USER_NAME];
    char password[MAX_SIZE_PASSWORD];
} sFileHeader;

void login()
{
    heading();
    unsigned char userName[MAX_SIZE_USER_NAME] = {0};
    unsigned char password[MAX_SIZE_PASSWORD] = {0};
    int L=0;
    sFileHeader fileHeaderInfo = {0};
    FILE *fp = NULL;
    printf("\n\t\t\t\tLogin...........");
    fp = fopen(FILE_NAME,"r");
    if(fp == NULL)
    {
        printf("File is not opened\n");
        exit(1);
    }
    fread (&fileHeaderInfo,FILE_HEADER_SIZE, 1, fp);
    fclose(fp);
    do
    {
        printf("\n\n\t\t\t\tUsername:");
        fgets(userName,MAX_SIZE_USER_NAME,stdin);
        printf("\n\t\t\t\tPassword:");
        fgets(password,MAX_SIZE_PASSWORD,stdin);
        if((!strcmp(userName,fileHeaderInfo.username)) && (!strcmp(password,fileHeaderInfo.password)))
        {
            system("cls");
            menu();
        }
        else
        {
            printf("\t\t\t\tLogin Failed Enter Again Username & Password\n\n");
            L++;
        }
    }
    while(L<=2);
    if(L>2)
    {
    printf("Login Failed");
        printf("\t\t\t\tSorry,Unknown User.");
        getch();
        system("cls");
    }
}

void updatepassword()
{   system("cls");
    sFileHeader fileHeaderInfo = {0};
    FILE *fp = NULL;
    unsigned char userName[MAX_SIZE_USER_NAME] = {0};
    unsigned char password[MAX_SIZE_PASSWORD] = {0};
    printf("\n\n\t\t\t\t Give a new password and username.......");
    printf("\n\n\t\t\t========================================================================");
    fp = fopen(FILE_NAME,"r+");
    if(fp == NULL)
    {
        printf("File is not opened\n");
        exit(1);
    }
    fread (&fileHeaderInfo,FILE_HEADER_SIZE, 1, fp);
    if (fseek(fp,0,SEEK_SET) != 0)
    {
        fclose(fp);
        printf("\n\t\t\tFacing issue while updating password\n");
        exit(1);
    }
    printf("\n\n\t\t\tNew Username:");
    fflush(stdin);
    fgets(userName,MAX_SIZE_USER_NAME,stdin);
    printf("\n\n\t\t\tNew Password:");
    fflush(stdin);
    fgets(password,MAX_SIZE_PASSWORD,stdin);
    strncpy(fileHeaderInfo.username,userName,sizeof(userName));
    strncpy(fileHeaderInfo.password,password,sizeof(password));
    fwrite(&fileHeaderInfo,FILE_HEADER_SIZE, 1, fp);
    fclose(fp);
    printf("\n\t\t\tYour Password has been changed successfully");
    printf("\n\t\t\tLogin Again..............");
    fflush(stdin);
    getchar();
    exit(1);
}

void init()
{

    FILE *fp = NULL;
    int status = 0;
    const char defaultUsername[] ="123\n";
    const char defaultPassword[] ="123\n";
    sFileHeader fileHeaderInfo = {0};
    status = isFileExists(FILE_NAME);
    if(!status)
    {
        //create the binary file
        fp = fopen(FILE_NAME,"w");
        if(fp != NULL)
        {
            //Copy default password
            strncpy(fileHeaderInfo.password,defaultPassword,sizeof(defaultPassword));
            strncpy(fileHeaderInfo.username,defaultUsername,sizeof(defaultUsername));
            fwrite(&fileHeaderInfo,FILE_HEADER_SIZE, 1, fp);
            fclose(fp);
        }
    }
}

int isFileExists(const char *path)
{
    // Try to open file
    FILE *fp = fopen(path, "r");
    int status = 0;
    // If file does not exists
    if (fp != NULL)
    {
        status = 1;
        // File exists hence close file
        fclose(fp);
    }
    return status;
}
void addbook(){
    system("cls");

    printf("\n\n\n\t\t\t\t\t\t    ********** WANT TO ADD BOOK ? ***********     ");
    printf("\n\t\t       =====================================================================================");
    file= fopen("books.txt","a+");//ab+
    int d1;
    int count1 =0;
    printf("\n\n\t\t\t  Enter Id :");
    fflush(stdin);
    scanf("%d",&d1);
    rewind(file);
    while(fread(&a,sizeof(a),1,file)==1)
   {
       if(d1==a.id)
       {
           printf("\n\n\t\t\tthis book is already in library...........\n");

           count1=1;


       }
   }
   if (count1==1)
   {
       printf("\n\t\t       =========================================================================");
       printf("\n");
       printf("\t\t\t");
       printf("press enter for menu");

       fflush(stdin);
       getchar();
       system("cls");

       menu();
   }
   a.id=d1;
   printf("\n\t\t\tEnter book name : ");
   fflush(stdin);

   gets(a.name);
   printf("\n\t\t\tEnter author name : ");
   fflush(stdin);
   gets(a.author);

        //scanf("%s",a.author);
   printf("\n\t\t\tEnter book quantity : ");
   fflush(stdin);
   scanf("%d",&a.quantity);
   printf("\n\t\t\tEnter book rack no : ");
   fflush(stdin);

   scanf("%d",&a.rack);
   fseek(file,0,SEEK_END);
   fwrite(&a,sizeof(a),1,file);
   fclose(file);
   printf("\n\t\t\tbook added successfully...........\n");
   printf("\n\t\t       =========================================================================");
   printf("\n\t\tpress enter for menu");
   fflush(stdin);
   getchar();
   system("cls");
   menu();



}

void viewbook()
{
    system("cls");
    int count2 =0;


    printf("\n\n\t\t\t\t **************** ALL THE AVAILABLE BOOKS ********************\n\n");
    printf("\n\t\t ===============================================================================");
    printf("\n\n\tID\t\tName                            Author                       Quantity                   Rack\n\n");
    file=fopen("books.txt","r");//rb
    while(fread(&a,sizeof(a),1,file)==1)
    {
        printf("\t%d",a.id);
        //printf("\t");
       // puts(a.name);
        printf("\t\t%s",a.name);
        printf("\t\t%s",a.author);
        printf("\t\t\t%d",a.quantity);
        printf("\t\t\t%d\n",a.rack);
        count2=count2+a.quantity;
    }
    fclose(file);
    printf("\n\n\t\t*******************************************************************************");
    printf("\n\n\tTotal number of book is : %d",count2);
    printf("\n\n\n\n\n\tpress enter to continue");
    fflush(stdin);
    getchar();
    system("cls");
    menu();

}

void searchbook()
{
    char s1[100];int count3=0;
    system("cls");
    printf("\n\n\t\t\t\t**************** Search Book *********************");
    printf("\n\t\t ===============================================================================");
    printf("\n\n\t\t \t\tsearching book........");
    file=fopen("books.txt","r");//rb
    printf("\n\n\t\t\t\t Enter book name : ");
    fflush(stdin);
    gets(s1);
    while(fread(&a,sizeof(a),1,file)==1)
          {
              if(strcmp(s1,a.name)==0)
            {
                printf("\n\n\t\t\t\tBook is in stock.....");
                printf("\n\n\t\t\t\tID : %d",a.id);
                printf("\n\n\t\t\t\tName : %s",a.name);
                printf("\n\n\t\t\t\tAuthor : %s",a.author);
                printf("\n\n\t\t\t\tRack : %d",a.rack);
                printf("\n\n\t\t\t\tQuantity : %d",a.quantity);
                count3=1;
            }
          }
          if(count3==0)
          {
              printf("\n\n\t\t Book not found.......");

          }

          printf("\n\n\t\tpress any key");
          fflush(stdin);
          getchar();
          system("cls");
          menu();
}

void editbook(){
int d4;
system("cls");
printf("\n\n\t\t\t\t************** Edit book ***************\n\n");
printf("\n\t\t ===============================================================================");
file=fopen("books.txt","r+");//rb+
printf("\n\n\t\t\t\tEnter ID : ");
scanf("%d",&d4);int count4=0;
while(fread(&a,sizeof(a),1,file)==1)
{
    if(d4==a.id)
    {

        printf("\n\n\t\t\t\tBook is available\n\n");
        printf("\n\n \t\t\t\tId :%d ",a.id);
        printf("\n\n\t\t\t\tEnter new name : ");
        fflush(stdin);
        gets(a.name);
        printf("\n\n\t\t\t\tEnter new Author : ");
        fflush(stdin);
        gets(a.author);
        printf("\n\n\t\t\t\tEnter new Quantity : ");
        scanf("%d",&a.quantity);
        printf("\n\n\t\t\t\tEnter new Rack : ");
        scanf("%d",&a.rack);
        fseek(file,ftell(file)-sizeof(a),0);
        fwrite(&a,sizeof(a),1,file);
        fclose(file);
        count4=1;

    }
 }
 if(count4==0)

   {
    printf("\n\n\t\t\t\tBook is not found");

    }
    printf("\n\n\t\t\t\tpress any key....");

    fflush(stdin);
    getchar();
    system("cls");
    menu();


}
void deletebook()
{
    system("cls");
    printf("\n\n\n\n\t\t\t\t************** WANT TO DELETE BOOK ? ****************");
    printf("\n\t\t ===============================================================================");

    printf("\n\n\n\n\t\t\t\tEnter id for delete book :  ");
    int s ,count5;
    scanf("%d",&s);
    file=fopen("books.txt","r+");
    rewind( file);
    while(fread(&a,sizeof(a),1,file)==1)
    {
        if(s==a.id)
        {
            printf("\n\n\t\t\t\t book is available");
            printf("\n\n\t\t\t\t Book name : %s",a.name);
            printf("\n\n\t\t\t\t Author name : %s",a.author);
            printf("\n\n\t\t\t\t Rack no : %d",a.rack);
            //printf("\n\n\t\t\t\t Book name : %s",a.name);
            count5=1;

        }

    }
    if(count5==0)
    {
        printf("\n\n\t\t\t\t book is not available ........");

    }
    else
    {
        file2=fopen("text.txt","w+");//wb+
        rewind(file);
        while(fread(&a,sizeof(a),1,file)==1)
        {
            if(s!=a.id)
            {   fseek(file2,ftell(file2)-sizeof(a),0);
                fwrite(&a,sizeof(a),1,file2);

            }
        }
        fclose(file);
        fclose(file2);
        remove ("books.txt");
        rename("text.txt","books.txt");
        file=fopen("books.txt","r");
        fclose(file);

    }
    printf("\n\n\t\t\t\t press any key");
    fflush(stdin);
    getchar();
    system("cls");
    menu();

}




void heading()
{
  //  printf("\n\n\n\t\t\t\t********WELCOME TO LIBRARY MANAGEMENT SYSTEM********\n\n\n");
    //void welcomeMessage()


    printf("\n\n\n");
    printf("\n\t\t    ******************************************************************************************\n\n\n");
    printf("\n\t\t        =========================================================================");
    printf("\n\t\t        |                                                                       |");
    printf("\n\t\t        |                                                                       |");
    printf("\n\t\t        |                                                                       |");
    printf("\n\t\t        |                 WELCOME TO LIBRARY MANAGEMENT SYSTEM                  |");
    printf("\n\t\t        |                                                                       |");
    printf("\n\t\t        |                                                                       |");
    printf("\n\t\t        |                                                                       |");
    printf("\n\t\t        |                                                                       |");
    printf("\n\t\t        |                                                                       |");
    printf("\n\t\t        |                                                                       |");
    printf("\n\t\t        =========================================================================");
    printf("\n\n\n\t\t******************************************************************************************\n");
    //printf("\n\n\n\t\t\t Enter any key to continue.....");
    //getch();


}
void menu()
{   int n;
    printf("\n\n\n\t\t\t\t\t                       ********* MAIN MENU **********\n\n");
    printf("\n\t\t\t\t      ===========================================================================");
    printf("\n\n\t\t\t\t1.Add book\n\n");
    printf("\t\t\t\t2.Delete book\n\n");
    printf("\t\t\t\t3.Search book\n\n");
    printf("\t\t\t\t4.Edit book\n\n");
    printf("\t\t\t\t5.View book list\n\n");
    printf("\t\t\t\t6.Help\n\n");
    printf("\t\t\t\t7.Update password\n\n");
    printf("\t\t\t\t8.Exit\n\n");

    printf("\t\t\t\t=============================================================================\n");
    printf("\t\t\t\tEnter your choice : ");
    scanf("%d",&n);
    if(n==1)
    {
       system("cls");
      // printf("\n\n\n\t\t\t\t Will you want to add book in library     al .........");
       //printf("how are you");
        addbook();
    }
    else if(n==2)
    {
        deletebook();
    }
    else if(n==3)
    {
        searchbook();
    }
    else if(n==4)
    {
        editbook();
    }
    else if(n==5)
    {
        viewbook();
    }
    else if(n==6)
    {
        help();
    }
    else if(n==8)
    {
        exitt();
    }
    else if(n==7)
    {
        updatepassword();
    }
    else
    {
        printf("Opps ! Your choice is wrong.Try valid option......\n\n");
        printf("Press enter to continue and choose a correct option\n");
        fflush(stdin);
        getchar();
        system("cls");
        menu();


    }

    //fflush(stdin);
    //getchar();
}
void help()
{
    system("cls");
    printf("\n\n\t\t\t\t***************** Help Section *******************");
    printf("\n\t\t ===============================================================================");
    printf("\n\n\t\t\t\t\t**WELCOME TO LIBRARY MANAGEMENT SYSTEM");
    printf("\n\n\t\t\t\t\t**PASSWORD is lib123");
    printf("\n\n\t\t\t\t\t**You can add boook in library ");
    printf("\n\n\t\t\t\t\t**See all features under main menu");
    printf("\n\n\t\t\t\t\t**You can use all of them");
    printf("\n\n\t\t\t\t\t**press any key..... to back main menu");
    printf("\n\n\t\t\t\t\t**thank you........");
    fflush(stdin);
    getchar();
    system("cls");
    menu();

}
void exitt()
{
    system("cls");
    printf("\n\n\t\t\t\tThank you for staying with this sytem...........");
    printf ("\n\n\t\t\t\tpress enter to exit");
    for(int i=1;i<1e9;i++)
    {

    }
    exit(0);


}






