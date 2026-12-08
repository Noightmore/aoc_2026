#include <stdio.h>
#include <alloca.h>
#include <stdlib.h>
#include <string.h>

#define FILE_PATH_EXAMPLE "../src/aoc2026lib/day2/day2_example.txt"
#define FILE_PATH "../src/aoc2026lib/day2/day2_real.txt"
typedef long long ll;

char waypoints[] = "roygbv";

ll day2_part1() {
    //FILE *file = fopen(FILE_PATH_EXAMPLE, "r");
    FILE *file = fopen(FILE_PATH, "r");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    char line[2048];
    if (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }
    fclose(file);

    ll starting_index = 0;
    int waypoints_len = strlen(waypoints);
    for (size_t i = 0; i < strlen(line); i++) {
        const char c = line[i];
        //printf("%c", c);
        if (c == '\n') {
            break;
        }

        ll relative_index = -1;
        for (int j = 0; j < waypoints_len; j++) {
           if (waypoints[j] == c) {
                printf("Found %c at index %d\n", c, j);
                relative_index = j;
                break;
            }
        }

        if (relative_index == -1) {
            printf("Error: Character %c not found in waypoints\n", c);
            return 1;
        }

        // get current position in the waypoints circus
        ll current_pos = starting_index % waypoints_len;
        printf("Position value: %c\n", waypoints[current_pos]);
        printf("Current position: %lld\n", current_pos);
        printf("starting_index: %lld\n", starting_index);

        // is it left or right?
        if (relative_index > current_pos) {
            printf("normal addition %lld\n", relative_index - current_pos);
            starting_index += relative_index - current_pos;
        } else if (relative_index < current_pos) {
            printf("underflow! %lld\n", waypoints_len - current_pos + relative_index);
            starting_index += waypoints_len - current_pos + relative_index;
        }
        else {
           starting_index += waypoints_len;
        }
    }

    printf("Final position: %lld\n", starting_index);
    return 0;
}

ll day2_part2() {
    //FILE *file = fopen(FILE_PATH_EXAMPLE, "r");
    FILE *file = fopen(FILE_PATH, "r");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    char line[2048];
    if (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }
    fclose(file);

    ll starting_index = 0;
    int waypoints_len = strlen(waypoints);
    for (size_t i = 0; i < strlen(line); i++) {
        const char c = line[i];
        //printf("%c", c);
        if (c == '\n') {
            break;
        }

        ll relative_index = -1;
        for (int j = 0; j < waypoints_len; j++) {
            if (waypoints[j] == c) {
                relative_index = j;
                break;
            }
        }

        if (relative_index == -1) {
            printf("Error: Character %c not found in waypoints\n", c);
            return 1;
        }

        // get current position in the waypoints circus
        ll current_pos = starting_index % waypoints_len;

        // is it left or right?
        if (relative_index > current_pos) {
            starting_index += relative_index - current_pos;
        } else if (relative_index < current_pos) {
            starting_index += waypoints_len - current_pos + relative_index;
        }
        else {
            starting_index += waypoints_len;
        }
    }

    printf("Final position: %lld\n", starting_index);
    return 0;
}

int day2() {
    day2_part1();
    day2_part2();
    return 0;
}
