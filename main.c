#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account
{
    int accountNumber;
    char name[50];
    float balance;
};

void createAccount()
{
    FILE *file = fopen("accounts.dat", "ab");
    struct Account acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accountNumber);

    printf("Enter Name: ");
    scanf(" %[^\n]", acc.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, file);
    fclose(file);

    printf("\nAccount Created Successfully!\n");
}

void depositMoney()
{
    FILE *file = fopen("accounts.dat", "rb+");
    struct Account acc;
    int accNum;
    float amount;
    int found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNum);

    while (fread(&acc, sizeof(acc), 1, file))
    {
        if (acc.accountNumber == accNum)
        {
            printf("Enter Amount to Deposit: ");
            scanf("%f", &amount);

            acc.balance += amount;

            fseek(file, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, file);

            printf("Deposit Successful! New Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(file);
}

void withdrawMoney()
{
    FILE *file = fopen("accounts.dat", "rb+");
    struct Account acc;
    int accNum;
    float amount;
    int found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNum);

    while (fread(&acc, sizeof(acc), 1, file))
    {
        if (acc.accountNumber == accNum)
        {
            printf("Enter Amount to Withdraw: ");
            scanf("%f", &amount);

            if (amount > acc.balance)
            {
                printf("Insufficient Balance!\n");
            }
            else
            {
                acc.balance -= amount;

                fseek(file, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, file);

                printf("Withdrawal Successful! New Balance: %.2f\n", acc.balance);
            }

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(file);
}

void viewAccount()
{
    FILE *file = fopen("accounts.dat", "rb");
    struct Account acc;
    int accNum;
    int found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNum);

    while (fread(&acc, sizeof(acc), 1, file))
    {
        if (acc.accountNumber == accNum)
        {
            printf("\nAccount Details:\n");
            printf("Account Number: %d\n", acc.accountNumber);
            printf("Name: %s\n", acc.name);
            printf("Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(file);
}

int main()
{
    int choice;

    do
    {
        printf("\n====== Bank Management System ======\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. View Account\n");
        printf("0. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createAccount();
            break;
        case 2:
            depositMoney();
            break;
        case 3:
            withdrawMoney();
            break;
        case 4:
            viewAccount();
            break;
        case 0:
            printf("Thank you!\n");
            break;
        default:
            printf("Invalid Choice!\n");
        }

    } while (choice != 0);

    return 0;
}
