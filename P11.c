#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    float marks;
};

int main() {
    FILE *fp;
    struct Student s;
    int searchRoll;
    int found = 0;

    fp = fopen("students.dat", "rb+");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    printf("Enter roll number to update: ");
    scanf("%d", &searchRoll);

    while (fread(&s, sizeof(struct Student), 1, fp) == 1) {

        if (s.roll == searchRoll) {

            printf("Enter new marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -sizeof(struct Student), SEEK_CUR);

            fwrite(&s, sizeof(struct Student), 1, fp);

            found = 1;
            printf("Record updated successfully.");
            break;
        }
    }

    if (found == 0)
        printf("Student not found.");

    fclose(fp);

    return 0;
}