#include <stdio.h>
#include <string.h>

int main() {
    FILE *input, *output;
    char word[100];
    char search[100], replace[100];

    input = fopen("input.txt", "r");
    output = fopen("output.txt", "w");

    if (input == NULL || output == NULL) {
        printf("Error opening file.");
        return 1;
    }

    printf("Enter word to search: ");
    scanf("%s", search);

    printf("Enter replacement word: ");
    scanf("%s", replace);

    while (fscanf(input, "%s", word) != EOF) {

        if (strcmp(word, search) == 0)
            fprintf(output, "%s ", replace);
        else
            fprintf(output, "%s ", word);
    }

    fclose(input);
    fclose(output);

    printf("Word replaced successfully.");

    return 0;
}