#include <stdio.h>
#include <stdlib.h>

struct BankAccount
{
    int accNo;
    char name[50];
    float balance;
};

// Save account details to file
void saveAccount(struct BankAccount acc)
{
    FILE *fp = fopen("account.dat", "wb");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    fwrite(&acc, sizeof(struct BankAccount), 1, fp);
    fclose(fp);
}

// Load account details from file
void loadAccount(struct BankAccount *acc)
{
    FILE *fp = fopen("account.dat", "rb");

    if (fp == NULL)
    {
        printf("Creating New Account...\n");

        acc->accNo = 1001;

        printf("Enter Account Holder Name: ");
        scanf(" %[^\n]", acc->name);

        acc->balance = 0.0;

        saveAccount(*acc);
        return;
    }

    fread(acc, sizeof(struct BankAccount), 1, fp);
    fclose(fp);
}

// Deposit Function
void deposit(struct BankAccount *acc)
{
    float amount;

    printf("Enter Amount to Deposit: ");
    scanf("%f", &amount);

    if (amount > 0)
    {
        acc->balance += amount;
        saveAccount(*acc);

        printf("Deposit Successful!\n");
        printf("Current Balance: %.2f\n", acc->balance);
    }
    else
    {
        printf("Invalid Amount!\n");
    }
}

// Withdraw Function
void withdraw(struct BankAccount *acc)
{
    float amount;

    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid Amount!\n");
    }
    else if (amount > acc->balance)
    {
        printf("Insufficient Balance!\n");
    }
    else
    {
        acc->balance -= amount;
        saveAccount(*acc);

        printf("Withdrawal Successful!\n");
        printf("Current Balance: %.2f\n", acc->balance);
    }
}

// Balance Enquiry Function
void checkBalance(struct BankAccount acc)
{
    printf("\n----- ACCOUNT DETAILS -----\n");
    printf("Account Number : %d\n", acc.accNo);
    printf("Account Holder : %s\n", acc.name);
    printf("Balance        : %.2f\n", acc.balance);
}

int main()
{
    struct BankAccount account;
    int choice;

    loadAccount(&account);

    do
    {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Balance Enquiry\n");
        printf("4. Exit\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                deposit(&account);
                break;

            case 2:
                withdraw(&account);
                break;

            case 3:
                checkBalance(account);
                break;

            case 4:
                printf("Thank You for Using the Banking System!\n");
                break;

            default:
                printf("Invalid Choice! Please Try Again.\n");
        }

    } while (choice != 4);

    return 0;
}