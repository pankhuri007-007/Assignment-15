#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    char gender[20];
    float marks;
    float attendance;
};

int main() {
    FILE *fp, *clean, *report;
    struct Student s[100];
    int count = 0, duplicate = 0, invalid = 0, corrected = 0;
    int i, j;
    float totalMarks = 0, average;
    char line[200];

    fp = fopen("students.csv", "r");

    if (fp == NULL) {
        printf("Error opening students.csv");
        return 1;
    }

    /* Skip header */
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp)) {

        /* Remove blank lines */
        if (line[0] == '\n')
            continue;

        if (sscanf(line, "%d,%49[^,],%d,%19[^,],%f,%f",
                   &s[count].id,
                   s[count].name,
                   &s[count].age,
                   s[count].gender,
                   &s[count].marks,
                   &s[count].attendance) == 6) {

            /* Check invalid values */
            if (s[count].marks < 0 || s[count].marks > 100 ||
                s[count].attendance < 0 || s[count].attendance > 100) {
                invalid++;
                continue;
            }

            /* Check duplicate ID */
            int isDuplicate = 0;

            for (j = 0; j < count; j++) {
                if (s[j].id == s[count].id) {
                    isDuplicate = 1;
                    break;
                }
            }

            if (isDuplicate) {
                duplicate++;
                continue;
            }

            totalMarks += s[count].marks;
            count++;
        }
    }

    fclose(fp);

    average = totalMarks / count;

    /* Create cleaned CSV */
    clean = fopen("cleaned_students.csv", "w");

    fprintf(clean, "ID,Name,Age,Gender,Marks,Attendance\n");

    for (i = 0; i < count; i++) {
        fprintf(clean, "%d,%s,%d,%s,%.2f,%.2f\n",
                s[i].id, s[i].name, s[i].age,
                s[i].gender, s[i].marks,
                s[i].attendance);
    }

    fclose(clean);

    /* Create report */
    report = fopen("report.txt", "w");

    fprintf(report, "Original records: %d\n",
            count + duplicate + invalid);
    fprintf(report, "Duplicate records: %d\n", duplicate);
    fprintf(report, "Invalid records: %d\n", invalid);
    fprintf(report, "Corrected records: %d\n", corrected);
    fprintf(report, "Final records: %d\n", count);

    fclose(report);

    printf("Dataset cleaned successfully.");

    return 0;
}