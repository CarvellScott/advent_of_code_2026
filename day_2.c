#include <stdio.h>
#include <string.h>

int calc_dist(const char start, const char end) {
    if (start == end) {
        return 6;
    }
    const char *pattern = "roygbvroygbv";
    const char *idx_start = strchr(pattern, start);
    const char *idx_end = strchr(idx_start, end);
    return idx_end - idx_start;
}

int main(char* argc, char** argv) {
    char line[4096];
    int input_len = 0;

    // reading the file, nothing too special
    FILE *fp = NULL;
    const char *filename = "day_2_input.txt";
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror(filename);
        return 1;
    }
    fgets(line, sizeof(line), fp);
    fclose(fp);

    const char *points = line;
    printf("%s\n", points);
    // The solution to part 1 is gonna need a 2-pointer approach, kinda. First waypoint is where you are, second waypoint is where you're going next, so the distance added is determined by the pairing.
    // rr, oo, yy, etc are all gonna be a distance of 5 each.
    int total_distance = 0;
    char prev = 'r';
    int frequencies[6] = {0, 0, 0, 0, 0, 0};
    for (int i=0; i < strlen(points) && points[i] != '\n'; i++) {
        switch (points[i]) {
            case 'r':
                frequencies[0] += 1;
                break;
            case 'o':
                frequencies[1] += 1;
                break;
            case 'y':
                frequencies[2] += 1;
                break;
            case 'g':
                frequencies[3] += 1;
                break;
            case 'b':
                frequencies[4] += 1;
                break;
            case 'v':
                frequencies[5] += 1;
                break;
        }

        int distance = calc_dist(prev, points[i]);
        total_distance += distance;
        // Uncomment to visualize per-iteration calculations
        //printf("%c%c: %d\n", prev, points[i], distance);
        prev = points[i];
    }
    printf("Part 1: %s = %d\n\n", points, total_distance);

    // Counting frequencies again, don't actually need to sort the input
    const char *sequence = "roygbv";
    for (int i = 0; i < 6; i++) {
        // Uncomment ot visualize frequencies
        //printf("%c: %d\n", sequence[i], frequencies[i]);
    }
    // The second-longest distance is obtained from the previous letter in the sequence
    prev = 'r';
    total_distance = 0;
    for (int i = 6; i > 0; i--) {
        while (frequencies[i % 6]) {
            char next = sequence[i % 6];
            int distance = calc_dist(prev, next);
            total_distance += distance;
            frequencies[i % 6]--;
            prev = next;
        }

    }
    printf("Part 2: %s = %d", points, total_distance);

    return 0;
}
