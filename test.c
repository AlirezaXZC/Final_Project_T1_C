#include<stdlib.h>
#include<stdio.h>
#include<stdbool.h>
#define MAX_NAME_LENGTH 50



///structs *********************************************
struct student
{
    char name[MAX_NAME_LENGTH];
    char lname[MAX_NAME_LENGTH];
    char password[9];
    int counter_p;
    int balance; //balance per each person
    int buy;
    int check_p;
    char mId[12];
    char ID;// National code
} std[50];


struct food
{
    char Breakfast[6][MAX_NAME_LENGTH];
    char price_b[MAX_NAME_LENGTH];
    char Lunch[6][MAX_NAME_LENGTH];
    char price_l[MAX_NAME_LENGTH];
    char Dinner[6][MAX_NAME_LENGTH];
    char price_d[MAX_NAME_LENGTH];
}day[6]; // Days of the week

///*****************************************************


///global var ******************************************
char first_pass[9] = "Cscore";
char second_pass[9];
char pass[9];
int result;
int select;
int select_admin;
int attempt = 0;
static int member_count = 0;
char daysOfWeek[6][15] = {"Saturday","Sunday", "Monday", "Tuesday", "Wednesday", "Thursday" };
int loop3 = 1;
int choice;

bool valid;
bool Received = false;

///*****************************************************



///prototypes*******************************************

bool check_member();
int Login_Page();

///*****************************************************



///login page *****************************************

int Login_Page()
{
    int select;
    printf("Login Page:");
    printf("\n\t 1- Enter as an administrator");
    printf("\n\t 2- Enter as a member");
    printf("\n\t 3- Exit\n");
    scanf("%d", &select);
    return select;

}

///***************************************************



///pass validation ***********************************
int valid_check(char *pass)
{
    int length, has_lower = 0, has_upper = 0;
    length=strlen(pass);

    for (length = 0; pass[length] != '\0'; length++) {} // checking for length of string

    ///checking for capital or small character
    for (int i = 0; i < length; i++)
    {
        if (islower(pass[i]))
        {
            has_lower = 1;
        }
        else if (isupper(pass[i]))
        {
            has_upper = 1;
        }
    }

    if (has_lower && has_upper)
    {
        printf("valid pass!\n");
        return 1;
    }
    else
    {
        printf("invalid pass Try again!\n");
        return 0;
    }

}

///*********************************************************
void Food_reservation()
{
    for(int i =0;i<6;i++)
    {
        printf("breakfast for %s is :%s\n",daysOfWeek[i],day[i].Breakfast);
        printf("lunch for %s is :%s\n",daysOfWeek[i],day[i].Lunch);
        printf("dinner for %s is :%s\n",daysOfWeek[i],day[i].Dinner);

    }

}




///add or change food by admin ***********************************************
void add_change_food()
{
    for(int i =0;i<6;i++)
    {
        printf("Please enter breakfast and its price for the day %s",daysOfWeek[i]);
        scanf("%s",day[i].Breakfast);
        scanf("%s",day[i].price_b);
        printf("Please enter lunch and its price for the day %s",daysOfWeek[i]);
        scanf("%s",day[i].Lunch);
        scanf("%s",day[i].price_l);
        printf("Please enter dinner and its price for the day %s",daysOfWeek[i]);
        scanf("%s",day[i].Dinner);
        scanf("%s",day[i].price_d);

    }
    return;
}
///*********************************************************
///members duplicated check point ***********************************************

int isDuplicate(char *newId, char *newnationalcode)
{
    for (int i = 0; i < member_count; i++)
    {
        if (strcmp(newId, std[i].ID) == 0 && strcmp(newnationalcode, std[i].mId) == 0)
        {
            // Duplicate found
            return 1;
        }
    }
    // No duplicate found
    return 0;
}

///**********************************************************


/// changing pass point *************************************

void change_pass()
{
    int check=0;
    char search[MAX_NAME_LENGTH];
    char search1[MAX_NAME_LENGTH];
    printf("please enter ID:");
    scanf("%s",&search);
    for(int i =0;i<50;i++)
    {
        if(strcmp(search,std[i].ID)==0)
        {
            printf("name:%s\nlast-name:%s\nnational code:%s\nID:%s",std[i].name,std[i].lname,std[i].mId,std[i].ID);
            printf("Enter new password:");
            scanf("%s",&search);
            if(valid_check)
            {
            printf("Enter the password again");
            scanf("%s",search1);
            if(strcasecmp(search1,search)==0)
            {
                strcpy(std[i].password, search);
                check=1;
            }
        }
    }
    if(check=1)
        printf("Change password successfully");
    if(check=0)
        printf("Password change failed");
    else
    {
        printf("user not found");
    }
    }
    ///back to admin menu(loop)
}

///*************************************************************



///searching point *********************************************

void search()
{
    char search[MAX_NAME_LENGTH];
    int check=0;
    int loop=0;
    int x ;
    while(loop==0)
    {
    printf("Search Page:\n");
    printf("\t1-     Search member by family\n");
    printf("\t2-	 View inactive members\n");
    printf("\t3-	 Return back\n");
    scanf("%d",&x);
    switch(x)
    {
    case 1:
        system("cls");
        printf("Please enter the name you want to search:");
        scanf("%s",&search);
        for(int i =0;i<50;i++)
        {
            if(strcmp(search,std[i].name)==0)
            {
                printf("name:%s\nlast-name:%s\nnational code:%s\nID:%s",std[i].name,std[i].lname,std[i].mId,std[i].ID);
                check=1;

            }
        }
        if(check==0)
        {
            printf("There is no student with this name please try again");
            sleep(2);
            system("cls");

        }
        break;
    case 2:
        system("cls");
        printf("Please enter the ID you want to search:");
        scanf("%s",&search);
        for(int i =0;i<50;i++)
        {
            if(strcmp(search,std[i].ID)==0)
            {
                printf("name:%s\nlast-name:%s\nnational code:%s\nID:%s",std[i].name,std[i].lname,std[i].mId,std[i].ID);
                check=1;

            }
        }
        if(check==0)
        {
            printf("There is no student with this ID please try again");
            sleep(2);
            system("cls");

        }
        break;
    case 3:
        loop=1;
        break;
        ///back to admin menu(loop)



    }
    }


}

///************************************************************************


///add members point ******************************************************
void add_new_member()
{
    if (member_count >= 50)
    {
        printf("Maximum number of members reached.\n");
        return;
    }

    printf("Please enter name: ");
    scanf("%s", &std[member_count].name);

    printf("Please enter last-name: ");
    scanf("%s", &std[member_count].lname);


    printf("Please enter national code: ");
    scanf("%s", &std[member_count].mId);

    printf("Please enter the ID: ");
    scanf("%s", &std[member_count].ID);
    // Check for duplicate
    if(member_count!=0)
    {

        if (isDuplicate(std[member_count].mId, std[member_count].ID))
        {
            printf("This ID and national code are already in use. Please enter a different ID and national.\n");
            return;
        }

    }
    FILE* fstudent=fopen("std.txt","w");
    if (fstudent==NULL)
    {
        printf("error to open file");
        exit(1);
    }
    fwrite(&std[member_count],sizeof(struct student),1,fstudent);
    fclose(fstudent);

    member_count++; // Increment the count of members
    ///back to admin menu(loop)
    return;
}

///****************************************************************************


/// activation point **********************************************************
void view_active()
{
    printf("View Members:\n\t1- View active members\n\t2- View inactive members\n\t3- Return back\n");//menu
    int n;
    scanf("%d", &n);
    switch (n)
    {
    case (1):
        // view active member
        break;
    case (2):
        // view anactive member
        break;
    case (3):
        system("cls");
        ///back to admin menu(loop)
        return;
    }
}

///*****************************************************************************


/// admin menu *****************************************************************

void admin_menu()
{
    printf("Admin menu:\n");
    printf("\t 1- Add a new member\n");
    printf("\t 2- View active and inactive members\n");
    printf("\t 3- Search\n");
    printf("\t 4- Reset the password of members\n");
    printf("\t 5- Charge confirmation\n");
    printf("\t 6- Add/Change Food\n");
    printf("\t 7- Change administrator password\n");
    printf("\t 8- Logout\n");

    scanf("%d", &select_admin);

}
///****************************************************************************



///members menu ***************************************************

void Member_Menu()
{
    system("cls");



    printf("Member Menu:\n");
    printf("1. Food reservation\n");
    printf("2. Charge the account\n");
    printf("3. food receipt\n");
    printf("4. Logout\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

}

///*****************************************************************

///food menu() ********************************
void Food_menu()
{

}




///Get food() ***********************************************


void Get_food()
{
    system("cls");

    int Receive_choice;

    printf("Do you want to Receive your food?");
    printf("\n 1.Yes");
    printf("\n 2.No");
    printf("\n 3.Back");
    printf("\n Enter your choice: ");
    scanf("%d", &Receive_choice);

    switch(Receive_choice)
    {
        case 1:
            Received = true;
            printf("You received your food");
            sleep(2);
            break;
        case 2:
            printf("You did not received your food");
            sleep(2);
            std[result].counter_p++;
            if(std[result].counter_p==3)
                std[result].check_p=1;
            if(std[result].counter_p==4)
            printf("your account is blocked");
            sleep(2);
            return;


            break;
        case 3:
            printf("You selected: Back");
            sleep(1);
            break;
    }

    return;
}


///administrator page done *******************************************

void administrator()
{

    system("cls");
    printf("please enter your pass\n");
    printf("pass = ");
    scanf("%s", pass);




    while (attempt < 2)
    {
        ///***********/*/*/********************** note comp /////strcmp/// must change
        if (strcmp(first_pass, pass) == 0)
        {
            printf("you are in.\n");
            sleep(3);
            system("cls");
            return;
        }
        else
        {
             printf("your pass is wrong. %d attempt\n", attempt + 1);
             attempt++;

             printf("pass = ");
             scanf("%s", pass);

        }

        if(attempt == 2 )
        {
            timer();
            return;
        }



    }


}

///************************************************************************************************************



/// Membership***********************************************

void Membership()
{
    system("cls");

    valid = check_member();

    attempt = 0;
    while(attempt < 3)
    {


        if(valid == true)
        {
            printf("Login successful! Welcome to the Member Menu.\n");

            return;
        }
        else
        {
            printf("your pass is wrong. %d attempt\n", attempt + 1);
            attempt++;

        }

        if(attempt == 3 )
        {
            timer();
            return;
        }
        valid = check_member();

    }



}

///************************************************************************

    /**

    اینجا باید شماره دانشجویی رو با شماره دانشجویی که قبلا گرفتیم مقایسه کنیم
    بعد یک خروجی میگیریم که ترو یا فالس خواهد بود و آن را برمیگردانیم به تابع
    Membership
    پس از آن اگر درست باشد وار منو میشود و در غیر این صورت بازز به این تابع باز خواهیم گشت

    */

bool check_member()
{

    char stu_ID[12];
    char pass_code[9];

    system("cls");

    printf("Enter your 11-digit student number: ");
    scanf("%s", stu_ID);
    for(int i=0;i<50;i++)
    {
        if(strcmp(stu_ID,std[i].ID)==0)
        {
            result=i;
        }

    }

    printf("Enter your password (4 to 8 characters): ");
    scanf("%s", pass_code);
    if(strcmp(pass_code,std[result].password)==0)
        return true;
    else
        return false;

    /// for checking of this section we must have a database of student's information
    ///that we dont know about DB at this level of programming:/

}





/// timer complete ************************

void timer()
{
    system("cls");
    for(int i=6 ; i>=0 ; i--)
    {
        printf("%d\n", i);
        sleep(1);        /// 1s dalay
        system("cls");
    }
    attempt = 0;
    return;

}


///******************************************






int main()
{

    int loop = 0;
    while(loop == 0)
    {
        system("cls");
        select = Login_Page();
        switch(select)
        {

            case 1:
                administrator();

                int loop2 = 1;
                while(loop2)
                {
                    admin_menu();
                    switch(select_admin)
                    {
                        case 1:
                            system("cls");
                            add_new_member();
                            break;
                        case 2:
                            system("cls");
                            view_active();
                            break;
                        case 3:
                            system("cls");
                            search();
                            break;
                        case 4:
                            system("cls");
                            change_pass();
                            break;
//                      case 5:
                        case 6:
                            system("cls");
                            add_change_food();
                            break;
                        case 7:
                            system("cls");
                            printf("enter new password:");
                            scanf("%s",&second_pass);
                            if(valid_check(second_pass))
                            {
                                strcpy(first_pass,second_pass);
                                printf("Change password successfully");

                            }
                            else
                                printf("password is not valid");

                        case 8:
                            ///exit of admin menu(loop)
                            loop2 = 0;
                            break;
                    }
                }

                break;

            case 2:
                Membership();
                loop3 = 1;
                while(loop3)
                {
                    Member_Menu();
                     switch (choice)
                    {
                        case 1:
                            printf("You selected: Food reservation\n");
                            Food_reservation();
                            break;
                        case 2:
                            printf("You selected: Charge the account\n");
                            /// Charge the account()
                            break;
                        case 3:
                            printf("You selected: Food receipt\n");
                            Get_food();
                            break;
                        case 4:
                            printf("Logging out. Goodbye!\n");
                            loop3 = 0;
                            break;
                        default:
                        printf("Invalid choice. Please try again.\n");
                    }

                }
                //Enter as a member

                break;

            case 3:
                //Exit
                loop = 1;
                printf("HAVE A GOOD DAY");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                sleep(2);
                system("cls");



        }
    }


}
