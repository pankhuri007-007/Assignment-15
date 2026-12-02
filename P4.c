#include <stdio.h>

int main() {
    FILE *fp;
    int roll, marks;
    char name[50];
    char ch;

    /* Open file in append mode */
    fp = fopen("students.txt", "a");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    printf("Enter roll number: ");
    scanf("%d", &roll);

    printf("Enter name: ");
    scanf(" %[^\n]", name);

    printf("Enter marks: ");
    scanf("%d", &marks);

    /* Append record */
    fprintf(fp, "%d %s %d\n", roll, name, marks);

    fclose(fp);

    /* Open again for reading */
    fp = fopen("students.txt", "r");

    printf("\nComplete contents of students.txt:\n");

    while ((ch = fgetc(fp)) != EOF) {
        printf("%c", ch);
    }

    fclose(fp);

    return 0;
}