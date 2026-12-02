#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    FILE *fp;
    struct Student s[5];
    int i;

    /* Take details of 5 students */
    for (i = 0; i < 5; i++) {
        printf("\nEnter details of student %d:\n", i + 1);

        printf("Roll number: ");
        scanf("%d", &s[i].roll);

        printf("Name: ");
        scanf(" %[^\n]", s[i].name);

        printf("Marks: ");
        scanf("%f", &s[i].marks);
    }

    /* Write records to binary file */
    fp = fopen("students.dat", "wb");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    fwrite(s, sizeof(struct Student), 5, fp);
    fclose(fp);

    /* Read records from binary file */
    fp = fopen("students.dat", "rb");

    fread(s, sizeof(struct Student), 5, fp);
    fclose(fp);

    /* Display records */
    printf("\nStudent Records:\n");

    for (i = 0; i < 5; i++) {
        printf("\nRoll Number: %d", s[i].roll);
        printf("\nName: %s", s[i].name);
        printf("\nMarks: %.2f\n", s[i].marks);
    }

    return 0;
}