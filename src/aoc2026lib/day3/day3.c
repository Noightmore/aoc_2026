#define _XOPEN_SOURCE 700

#include <alloca.h>
#include <ftw.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EXAMPLES_FOLDER "../src/aoc2026lib/day3/examples"
#define REAL_FOLDER "../src/aoc2026lib/day3/real"
typedef long long ll;

int find_recs(char **line_matrix, const int row_count, const int row_length) {
    ll count = 0;
    // go through each row
    for (int row_index = 0; row_index < row_count; row_index++) {
        // look for # in a row
        for (int row_value_index = 0; row_value_index < row_length; row_value_index++) {
           if (line_matrix[row_index][row_value_index] == '#') {
               // # found, search rows below for another # in the same column
               for (int search_rows_index = row_index+1; search_rows_index < row_count; search_rows_index++) {
                   if (line_matrix[search_rows_index][row_value_index] == '#') {
                       // if found in the same column below, search for another # in the same row as the found one
                       for (int search_line_values_index = row_value_index+1; search_line_values_index < row_length; search_line_values_index++) {
                           if (line_matrix[row_index][search_line_values_index] == '#') {
                                 // if found in the same row, search for another # in the same column as the original found one
                               if (line_matrix[search_rows_index][search_line_values_index] == '#') {
                                   count++;
                               }
                           }
                       }
                   }
               }
           }
        }
    }
    return count;
}

int find_squares(char **line_matrix, const int row_count, const int row_length) {
    ll count = 0;

    // go through each row
    for (int row_index = 0; row_index < row_count; row_index++) {
        // look for # in a row
        for (int row_value_index = 0; row_value_index < row_length; row_value_index++) {
            if (line_matrix[row_index][row_value_index] == '#') {
                // # found, search rows below for another # in the same column
                for (int search_rows_index = row_index+1; search_rows_index < row_count; search_rows_index++) {
                    // # found in the same column below!
                    if (line_matrix[search_rows_index][row_value_index] == '#') {
                        int offset = search_rows_index - row_index;
                        int target_column = row_value_index + offset;
                        // check bounds
                        if (target_column < row_length &&
                            line_matrix[search_rows_index][row_value_index] == '#' &&
                            line_matrix[row_index][target_column] == '#' &&
                            line_matrix[search_rows_index][target_column] == '#') {
                            count++;
                            }
                    }
                }
            }
        }
    }
    return count;
}

// Load and process a file
void load_file(const char *path) {
    printf("File: %s\n", path);

    FILE *file = fopen(path, "r");
    if (!file) {
        perror(path);
        return;
    }

    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;

    char **line_matrix = NULL;
    int start = 0;
    int row_count;
    int row_length;
    while ((length = getline(&line, &capacity, file)) != -1) {
        //printf("%s", line);
        if (start == 0) {
            row_count = strlen(line) - 1;
            row_length = strlen(line);
            line_matrix = alloca(row_count * sizeof(char*));
        }
        char* new_line = alloca(row_length * sizeof(char));
        strcpy(new_line, line);
        line_matrix[start] = new_line;
        start++;
    }

    // print the whole matrix just to be safe its ok!!!!
    for (int i = 0; i < start; i++) {
        printf("%s", line_matrix[i]);
    }

    // find squares:
    int rec_count = find_squares(line_matrix, row_count, row_length);
    printf("Found %d squares\n", rec_count);

    free(line);
    fclose(file);
}

// Check whether the file has a .txt extension
int is_text_file(const char *path) {
    const char *filename = strrchr(path, '/');
    filename = filename ? filename + 1 : path;

    const char *ext = strrchr(filename, '.');

    return ext && strcmp(ext, ".txt") == 0;
}

// Called for every file and directory
int visit(const char *path, const struct stat *sb,
          int typeflag, struct FTW *ftwbuf) {

    if (typeflag == FTW_F && is_text_file(path)) {
        load_file(path);
    }

    return 0;
}

int day3_part1() {
    // Traverse the directory and process files
    char* folder_path = EXAMPLES_FOLDER;
    folder_path = REAL_FOLDER; // Override with real folder path
    if (nftw(folder_path, visit, 20, FTW_PHYS) == -1) {
        perror("nftw");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}


int day3() {
    day3_part1();
    return 0;
}