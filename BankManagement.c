#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Transaction {
    char description[100];
    struct Transaction* next;
};

struct Queue {
    struct Transaction* front;
    struct Transaction* rear;
};

struct Account {
    int accountNumber;
    int pin;
    float balance;
    struct Queue* transactionQueue;
    struct Account* next;
};

struct Account* createAccount(int accNum, int pin, float balance);
void insertAccount(struct Account** head, int accNum, int pin, float balance);
struct Account* findAccount(struct Account* head, int accNum);
void initializeQueue(struct Queue** q);
void enqueue(struct Queue* q, const char* desc);
void displayTransactions(struct Queue* q);
void deposit(struct Account* acc, float amount);
void withdraw(struct Account* acc, float amount);
void checkBalance(struct Account* acc);
void viewAllAccounts(struct Account* head);
void userMenu(struct Account** head);
void adminMenu(struct Account* head);
int main() {
    struct Account* accounts = NULL;
    int choice;
    printf("Welcome to ATM Management System\n");
    do {
        printf("\nMain Menu:\n");
        printf("1. User Mode\n");
        printf("2. Admin Mode\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                userMenu(&accounts);
                break;
            case 2:
                adminMenu(accounts);
                break;
            case 3:
                printf("Exiting system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);
    struct Account* temp;
    while (accounts != NULL) {
        temp = accounts;
        accounts = accounts->next;
        struct Transaction* t = temp->transactionQueue->front;
        while (t != NULL) {
            struct Transaction* next = t->next;
            free(t);
            t = next;
        }
        free(temp->transactionQueue);
        free(temp);
    }
    return 0;
}
struct Account* createAccount(int accNum, int pin, float balance) {
    struct Account* newAcc = (struct Account*)malloc(sizeof(struct Account));
    if (newAcc == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newAcc->accountNumber = accNum;
    newAcc->pin = pin;
    newAcc->balance = balance;
    newAcc->next = NULL;

    newAcc->transactionQueue = (struct Queue*)malloc(sizeof(struct Queue));
    initializeQueue(&(newAcc->transactionQueue));
    return newAcc;
}
void insertAccount(struct Account** head, int accNum, int pin, float balance) {
    struct Account* newAcc = createAccount(accNum, pin, balance);
    if (*head == NULL) {
        *head = newAcc;
    } else {
        struct Account* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newAcc;
    }
    printf("Account created successfully!\n");
}
struct Account* findAccount(struct Account* head, int accNum) {
    struct Account* temp = head;
    while (temp != NULL) {
        if (temp->accountNumber == accNum) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}
void initializeQueue(struct Queue** q) {
    (*q)->front = NULL;
    (*q)->rear = NULL;
}
void enqueue(struct Queue* q, const char* desc) {
    struct Transaction* newTrans = (struct Transaction*)malloc(sizeof(struct Transaction));
    if (newTrans == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newTrans->description, desc);
    newTrans->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newTrans;
    } else {
        q->rear->next = newTrans;
        q->rear = newTrans;
    }
}
void displayTransactions(struct Queue* q) {
    if (q->front == NULL) {
        printf("No transactions yet.\n");
        return;
    }
    struct Transaction* temp = q->front;
    printf("Transaction History:\n");
    while (temp != NULL) {
        printf("- %s\n", temp->description);
        temp = temp->next;
    }
}
void deposit(struct Account* acc, float amount) {
    if (amount > 0) {
        acc->balance += amount;
        char desc[100];
        sprintf(desc, "Deposited %.2f", amount);
        enqueue(acc->transactionQueue, desc);
        printf("Deposit successful. New balance: %.2f\n", acc->balance);
    } else {
        printf("Invalid amount!\n");
    }
}
void withdraw(struct Account* acc, float amount) {
    if (amount > 0 && amount <= acc->balance) {
        acc->balance -= amount;
        char desc[100];
        sprintf(desc, "Withdrew %.2f", amount);
        enqueue(acc->transactionQueue, desc);
        printf("Withdrawal successful. New balance: %.2f\n", acc->balance);
    } else {
        printf("Invalid amount or insufficient balance!\n");
    }
}
void checkBalance(struct Account* acc) {
    printf("Current balance: %.2f\n", acc->balance);
}
void viewAllAccounts(struct Account* head) {
    if (head == NULL) {
        printf("No accounts exist.\n");
        return;
    }
    struct Account* temp = head;
    printf("All Accounts:\n");
    while (temp != NULL) {
        printf("Account Number: %d, Balance: %.2f\n", temp->accountNumber, temp->balance);
        temp = temp->next;
    }
}
void userMenu(struct Account** head) {
    int choice, accNum, pin;
    float amount;
    struct Account* acc = NULL;
    do {
        printf("\nUser Mode:\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter account number: ");
                scanf("%d", &accNum);
                printf("Enter PIN: ");
                scanf("%d", &pin);
                insertAccount(head, accNum, pin, 0.0);
                break;
            case 2:
                printf("Enter account number: ");
                scanf("%d", &accNum);
                printf("Enter PIN: ");
                scanf("%d", &pin);
                acc = findAccount(*head, accNum);
                if (acc != NULL && acc->pin == pin) {
                    printf("Login successful!\n");
                    int subChoice;
                    do {
                        printf("\nAccount Menu:\n");
                        printf("1. Deposit\n");
                        printf("2. Withdraw\n");
                        printf("3. Check Balance\n");
                        printf("4. View Transaction History\n");
                        printf("5. Logout\n");
                        printf("Enter choice: ");
                        scanf("%d", &subChoice);

                        switch (subChoice) {
                            case 1:
                                printf("Enter amount: ");
                                scanf("%f", &amount);
                                deposit(acc, amount);
                                break;
                            case 2:
                                printf("Enter amount: ");
                                scanf("%f", &amount);
                                withdraw(acc, amount);
                                break;
                            case 3:
                                checkBalance(acc);
                                break;
                            case 4:
                                displayTransactions(acc->transactionQueue);
                                break;
                            case 5:
                                printf("Logged out.\n");
                                break;
                            default:
                                printf("Invalid choice!\n");
                        }
                    } while (subChoice != 5);
                } else {
                    printf("Invalid account or PIN!\n");
                }
                break;
            case 3:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);
}
void adminMenu(struct Account* head) {
    int choice;
    do {
        printf("\nAdmin Mode:\n");
        printf("1. View All Accounts\n");
        printf("2. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                viewAllAccounts(head);
                break;
            case 2:
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 2);
}
