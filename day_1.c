#include <stdio.h>

int main(char* argc, char** argv) {
    char line[8];
    int input_len = 0;
    int lines[4096];

    // reading the file, nothing too special
    FILE *fp = NULL;
    fp = fopen("day_1_input.txt", "r");
    if (fp == NULL) {
        perror("Error opening file for reading.");
        return 1;
    }
    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%d\n", &lines[input_len]);
        input_len++;
    }
    fclose(fp);

    // Counting frequency of each number. This only works because there's nothing over 3 digits in the data
    int frequencies[1000];
    for (int i=0; i < 1000; i++) {
        frequencies[i] = 0;
    }
    for (int i = 0; i < input_len; i ++) {
        int id = lines[i];
        frequencies[id]++;
    }

    // The dataset is small enough to explore manually-ish. From here is stuff specific to my input.
    // If the dataset were bigger, I'd need to use a min-heap and max-heap to track the 3 smallest and 3 largest items
    // I really don't feel like writing a heap though.
    for (int frequency=1; frequency < 3; frequency++) {
        for (int i = 0; i < 1000; i++) {
            if (frequencies[i] == frequency)
                printf("%d: %d\n", frequencies[i], i);
        }
    }

    for (int frequency=6; frequency < 8; frequency++) {
        for (int i = 0; i < 1000; i++) {
            if (frequencies[i] == frequency)
                printf("%d: %d\n", frequencies[i], i);
        }
    }
    return 0;
}
