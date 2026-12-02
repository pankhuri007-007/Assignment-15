#include <stdio.h>

int main() {
    FILE *fp;
    int numbers[10];
    int position, value, i;
    long location;

    printf("Enter 10 integers:\n");

    for (i = 0; i < 10; i++) {
        scanf("%d", &numbers[i]);
    }

    /* Store integers in binary file */
    fp = fopen("numbers.dat", "wb");

    if (fp == NULL) {
        printf("Error opening file.");
        return 1;
    }

    fwrite(numbers, sizeof(int), 10, fp);
    fclose(fp);

    /* Open file for reading */
    fp = fopen("numbers.dat", "rb");

    printf("Enter position (1-10): ");
    scanf("%d", &position);

    /* Move to required integer */
    fseek(fp, (position - 1) * sizeof(int), SEEK_SET);

    location = ftell(fp);

    fread(&value, sizeof(int), 1, fp);

    printf("Integer at position %d = %d\n", position, value);
    printf("File pointer position = %ld bytes\n", location);

    /* Move pointer back to beginning */
    rewind(fp);

    printf("After rewind, position = %ld", ftell(fp));

    fclose(fp);

    return 0;
}