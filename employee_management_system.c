/*
 * BPS SSP - Project No. 48
 * Employee Payroll Management System
 *
 * Team:
 *   Shaikh Aftab Alli          Regd: T202616860   Roll: 55
 *   Mir Mahammad Fawad Alam    Regd: T202617131   Roll: 35
 *   Sourabh Kumar              Regd: T202618153   Roll: 54
 */

#include <stdio.h>

#define MAX 50

struct Employee
{
    int id;
    char name[50];
    float basic;
};

struct Employee emp[MAX];
int count = 0;

void loadData();
void saveData();
void addEmployee();
void viewEmployees();
void generatePayslip();

int main()
{
    int choice;

    loadData();
    do
    {
        printf("\n===== EMPLOYEE PAYROLL SYSTEM =====\n");
        printf("1. Add employee\n");
        printf("2. View all employees\n");
        printf("3. Generate payslip\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addEmployee();
                break;
            case 2:
                viewEmployees();
                break;
            case 3:
                generatePayslip();
                break;
            case 4:
                printf("Thank you!\n");
                break;
            default:
                printf("Invalid choice. Enter 1 to 4.\n");
        }
    }
    while (choice != 4);

    return 0;
}

void loadData()
{
    FILE *fp;

    fp = fopen("employees.txt", "r");
    if (fp == NULL)
    {
        return;
    }

    while (count < MAX && fscanf(fp, "%d,%49[^,],%f", &emp[count].id, emp[count].name, &emp[count].basic) == 3)
    {
        count++;
    }
    fclose(fp);
}

void saveData()
{
    FILE *fp;
    int i;

    fp = fopen("employees.txt", "w");
    if (fp == NULL)
    {
        printf("Error: could not save the data.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        fprintf(fp, "%d,%s,%.2f\n", emp[i].id, emp[i].name, emp[i].basic);
    }
    fclose(fp);
}

void addEmployee()
{
    int i;
    int id;

    if (count == MAX)
    {
        printf("The list is full.\n");
        return;
    }

    printf("Enter employee ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (emp[i].id == id)
        {
            printf("This ID already exists.\n");
            return;
        }
    }

    emp[count].id = id;
    printf("Enter name: ");
    scanf(" %[^\n]", emp[count].name);
    printf("Enter basic salary: ");
    scanf("%f", &emp[count].basic);

    count++;
    saveData();
    printf("Employee added.\n");
}

void viewEmployees()
{
    int i;

    if (count == 0)
    {
        printf("No employees yet.\n");
        return;
    }

    printf("\n%-8s %-25s %10s\n", "ID", "Name", "Basic");
    printf("------------------------------------------------\n");
    for (i = 0; i < count; i++)
    {
        printf("%-8d %-25s %10.2f\n", emp[i].id, emp[i].name, emp[i].basic);
    }
}

void generatePayslip()
{
    int i, id, found = 0;
    float hra, da, gross, pf, tax, net;

    printf("Enter employee ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (emp[i].id == id)
        {
            found = 1;
            hra = emp[i].basic * 0.20;
            da = emp[i].basic * 0.10;
            gross = emp[i].basic + hra + da;
            pf = emp[i].basic * 0.12;

            if (gross > 50000)
            {
                tax = gross * 0.05;
            }
            else
            {
                tax = 0;
            }

            net = gross - pf - tax;

            printf("\n========== PAYSLIP ==========\n");
            printf("ID           : %d\n", emp[i].id);
            printf("Name         : %s\n", emp[i].name);
            printf("Basic salary : %.2f\n", emp[i].basic);
            printf("HRA (20%%)    : %.2f\n", hra);
            printf("DA (10%%)     : %.2f\n", da);
            printf("Gross salary : %.2f\n", gross);
            printf("PF (12%%)     : %.2f\n", pf);
            printf("Tax          : %.2f\n", tax);
            printf("-----------------------------\n");
            printf("Net salary   : %.2f\n", net);
            printf("=============================\n");
        }
    }

    if (found == 0)
    {
        printf("Employee not found.\n");
    }
}
