#include <stdio.h>

struct Employee {
    int id;
    char name[50];
    char department[50];
    float salary;
};

int main() {
    FILE *fp;
    struct Employee e;

    /* Append new employee */
    fp = fopen("employees.dat", "ab");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    printf("Enter Employee ID: ");
    scanf("%d", &e.id);

    printf("Enter Name: ");
    scanf(" %[^\n]", e.name);

    printf("Enter Department: ");
    scanf(" %[^\n]", e.department);

    printf("Enter Salary: ");
    scanf("%f", &e.salary);

    fwrite(&e, sizeof(struct Employee), 1, fp);
    fclose(fp);

    /* Read and display all records */
    fp = fopen("employees.dat", "rb");

    printf("\nAll Employee Records:\n");

    while (fread(&e, sizeof(struct Employee), 1, fp) == 1) {
        printf("\nID: %d", e.id);
        printf("\nName: %s", e.name);
        printf("\nDepartment: %s", e.department);
        printf("\nSalary: %.2f\n", e.salary);
    }

    fclose(fp);

    return 0;
}