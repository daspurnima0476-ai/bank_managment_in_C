#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account
{
    int accNum;
    char name[50];
    int age;
    char phone[50];
    float balance;
};

int login();
void createAccount();
void displayAccount();
void searchAccount();
void depositMoney();
void withdrawMoney(); 

int main()
{
    if(login()==0){
        return 0;
    }
    int choice;
    printf("******BANK MANAGEMENT SYSTEM******\n");
    while (1)
    {
        printf("\n1.Create new account\n");
        printf("2.Display account\n");
        printf("3.Search your account\n");
        printf("4.Deposit money\n");
        printf("5.Withdraw money\n");
        printf("6.Exit\n");
        printf("Enter your choice:\n");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            createAccount();
            break;

        case 2:
            displayAccount();
            break;

        case 3:
            searchAccount();
            break;

        case 4:
            depositMoney();
            break;
        
        case 5:
            withdrawMoney();
            break;

        case 6:
            printf("Exiting program....\n");
            exit(0);

        default:
            printf("Invalid choice!!!\n");
        }
    }

    return 0;
}
void createAccount()
{
    struct Account acc;
    FILE *fp;
    fp = fopen("bank.txt", "a");
    if (fp == NULL)
    {
        printf("File can't be openedd!!\n");
        return;
    }
    printf("Enter your account number:\n");
    scanf("%d", &acc.accNum);
    printf("Enter your name:\n");
    scanf("%s", acc.name);
    printf("Enter your age:\n");
    scanf("%d", &acc.age);
    printf("Enter your phone number:\n");
    scanf("%s", acc.phone);
    printf("Enter your initial balance:\n");
    scanf("%f", &acc.balance);

    fprintf(fp, "%d %s %d %s %f \n", acc.accNum, acc.name, acc.age, acc.phone, acc.balance);
    fclose(fp);
    printf("Account created successfully!!!\n");
}
void displayAccount()
{
    struct Account acc;
    FILE *fp;
    fp = fopen("bank.txt", "r");
    if (fp == NULL)
    {
        printf("\nNO RECORD FOUND!!!\n");
        return;
    }
    while (fscanf(fp, "%d %s %d %s %f\n", &acc.accNum, acc.name, &acc.age, acc.phone, &acc.balance) != EOF)
    {
        printf("\nAccount number:%d ", acc.accNum);
        printf("\nName:%s ", acc.name);
        printf("\nAge:%d ", acc.age);
        printf("\nPhone no.:%s ", acc.phone);
        printf("\nBalance:%f\n ", acc.balance);
    }
    fclose(fp);
}
void searchAccount()
{
    struct Account acc;
    FILE *fp;
    int searchAcc;
    int found = 0;

    fp = fopen("bank.txt", "r");
    if (fp == NULL)
    {
        printf("No record found!!!");
        return;
    }
    printf("\nEnter account number you want to search:\n");
    scanf("%d", &searchAcc);
    while (fscanf(fp, "%d %s %d %s %f ", &acc.accNum, acc.name, &acc.age, acc.phone, &acc.balance) != EOF)
    {
        if (acc.accNum == searchAcc)
        {
            printf("\nAccount found!!!\n");
            printf("\nName:%s ", acc.name);
            printf("\nAge=%d ", acc.age);
            printf("\nPhone no.=%s", acc.phone);
            printf("\nBalance=%d ", acc.balance);
            found = 1;
            break;
        }
    }
    if (found == 0)
    {
        printf("Account not found\n");
    }
    fclose(fp);
}
void depositMoney()
{
    struct Account acc;
    FILE *fp, *temp;
    int accSearch;
    int found = 0;
    float amount;

    fp = fopen("bank.txt", "r");
    temp = fopen("temp.txt", "w");
    if (fp == NULL || temp == NULL)
    {
        printf("Not found\n");
        return;
    }
    printf("\nEnter account number:\n");
    scanf("%d", &accSearch);
    printf("\nEnter deposit amount:\n");
    scanf("%f", &amount);

    while (fscanf(fp, "%d %s %d %s %f", &acc.accNum, acc.name, &acc.age, acc.phone, &acc.balance) != EOF)
    {
        if(acc.accNum==accSearch){
            acc.balance=acc.balance+amount;
            found=1;
            printf("Deposit successfully!!!\n");
            printf("Updated Balance:%f",acc.balance);
        }
         fprintf(temp,"%d %s %d %s %f\n",acc.accNum,acc.name,acc.age,acc.phone,acc.balance);
    }
    fclose(fp);
    fclose(temp);

    remove("bank.txt");
    rename("temp.txt","bank.txt");

    if(found==0){
        printf("Account not found!!!\n");
    }
   
}
void withdrawMoney(){
    struct Account acc;
    FILE *fp,*temp;
    int accSearch;
    int found=0;
    float amount;
    
    fp=fopen("bank.txt","r");
    temp=fopen("temp.txt","w");
    if(fp==NULL||temp==NULL){
        printf("NOT FOUND\n");
        return;
    }
    printf("Enter account number:\n");
    scanf("%d",&accSearch);
    printf("Enter amount to withdraw:\n");
    scanf("%f",&amount);
    while(fscanf(fp,"%d %s %d %s %f", &acc.accNum, acc.name, &acc.age, acc.phone, &acc.balance) != EOF){
        if(acc.accNum==accSearch){
            found=1;
            if(amount<=acc.balance){
                found=1;
                acc.balance=acc.balance-amount;
                printf("Withdrawl Successful!!!\n");
                printf("Remaining Balance:%f",acc.balance);
            }
            else{
                printf("Insufficient Balance.");
            }
        }

        fprintf(temp, "%d %s %d %s %f\n",
                acc.accNum,
                acc.name,
                acc.age,
                acc.phone,
                acc.balance);
    }
    fclose(fp);
    fclose(temp);
    remove("bank.txt");
    rename("temp.txt","bank.txt");
    if(found==0){
        printf("Account not found!\n");
    }
}

int login(){
    char username[50];
    char password[50];
    printf("======LOGIN======\n");
    printf("Enter username:\n");
    scanf("%s",username);
    printf("Enter password:\n");
    scanf("%s",password);
    if(strcmp(username,"admin")==0 && strcmp(password,"1234")==0){
        printf("Login Successful!!!\n");
        return 1;
    }
    else{
        printf("Invalid username or password.\n");
        return 0;
    }
}
