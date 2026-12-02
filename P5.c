#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp;
    char line[200];
    char longest[200];
    int lineNumber = 0;
    int maxLength = 0;

    fp = fopen("story.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        lineNumber++;

        printf("%d: %s", lineNumber, line);

        if (strlen(line) > maxLength) {
            maxLength = strlen(line);
            strcpy(longest, line);
        }
    }

    fclose(fp);

    printf("\nLongest line:\n%s", longest);

    return 0;
}