#include <stdio.h>

int main() {
    FILE *fp;
    int id, age;
    char name[50], gender[20];
    float marks, attendance;

    int count = 0;
    float totalMarks = 0, totalAttendance = 0;
    float highest = -1, lowest = 101;
    float highestAttendance = 0;

    int topID, topAge;
    char topName[50], topGender[20];

    fp = fopen("students.csv", "r");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    /* Skip header */
    fscanf(fp, "%*[^\n]\n");

    while (fscanf(fp, "%d,%49[^,],%d,%19[^,],%f,%f",
                  &id, name, &age, gender,
                  &marks, &attendance) == 6) {

        count++;
        totalMarks += marks;
        totalAttendance += attendance;

        if (marks > highest)
            highest = marks;

        if (marks < lowest)
            lowest = marks;

        if (attendance > highestAttendance) {
            highestAttendance = attendance;

            topID = id;
            topAge = age;

            sprintf(topName, "%s", name);
            sprintf(topGender, "%s", gender);
        }
    }

    fclose(fp);

    printf("\nNumber of records = %d\n", count);
    printf("Average marks = %.2f\n", totalMarks / count);
    printf("Highest marks = %.2f\n", highest);
    printf("Lowest marks = %.2f\n", lowest);
    printf("Average attendance = %.2f\n", totalAttendance / count);

    printf("\nStudent with highest attendance:\n");
    printf("ID: %d\n", topID);
    printf("Name: %s\n", topName);
    printf("Age: %d\n", topAge);
    printf("Gender: %s\n", topGender);
    printf("Attendance: %.2f\n", highestAttendance);

    return 0;
}