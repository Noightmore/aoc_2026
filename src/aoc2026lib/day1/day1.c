// https://adventofcode.com/2026/day/1

#include <stdio.h>
#include <alloca.h>
#include <stdlib.h>
#include <string.h>

#include "vector_h.hpp"
#include "dict_h.hpp"

#define FILE_PATH_EXAMPLE "../src/aoc2026lib/day1/day1_example.txt"
#define FILE_PATH "../src/aoc2026lib/day1/day1_real.txt"
typedef long long ll;
DEFINE_DICT(Dict, ll, int, NUM_EQUAL)

static int compare_values(const void *a, const void *b) {
    const DictEntry *ea = (const DictEntry *)a;
    const DictEntry *eb = (const DictEntry *)b;

    return (ea->value > eb->value) - (ea->value < eb->value);
}

ll calculate_top_n_most_common_things() {
    FILE *file = fopen(FILE_PATH, "r");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    ll top_3_multiplication = 1;
    Dict dict = {nullptr};
    char line[1024];

    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);

        // Process the line and update the dictionary
        ll value = (ll) atoi(line);
        DictEntry *entry = Dict_get(&dict, value);
        if (entry) {
            entry->value++;
        } else {
            DictEntry new_entry = {value, 1};
            push_back(&dict, new_entry);
        }
    }

    // sort dict by value
    qsort(dict.data, dict.size, sizeof(DictEntry), compare_values);

    printf("\n");
    // take the top 3 keys
    for (size_t i = dict.size - 1; i > dict.size - 4 && i > 0; i--) {
        printf("Key: %lld, Value: %d\n", dict.data[i].key, dict.data[i].value);
        top_3_multiplication *= dict.data[i].key;

    }

    fclose(file);
    return top_3_multiplication;
}

void day1_pt1() {
    const ll out = calculate_top_n_most_common_things();
    printf("\n");
    printf("Result: %lld\n", out);
}

ll calculate_top_n_least_common_things() {
    FILE *file = fopen(FILE_PATH, "r");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    ll top_3_multiplication = 1;
    Dict dict = {nullptr};
    char line[1024];

    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);

        // Process the line and update the dictionary
        ll value = (ll) atoi(line);
        DictEntry *entry = Dict_get(&dict, value);
        if (entry) {
            entry->value++;
        } else {
            DictEntry new_entry = {value, 1};
            push_back(&dict, new_entry);
        }
    }

    // sort dict by value
    qsort(dict.data, dict.size, sizeof(DictEntry), compare_values);

    printf("\n");
    // take the top 3 keys
    for (size_t i = 0; i < 3 && i < dict.size; i++) {
        printf("Key: %lld, Value: %d\n", dict.data[i].key, dict.data[i].value);
        top_3_multiplication *= dict.data[i].key;

    }

    fclose(file);
    return top_3_multiplication;
}

void day1_pt2() {
    const ll out = calculate_top_n_least_common_things();
    printf("\n");
    printf("Result: %lld\n", out);
}

int day1() {
    day1_pt1();
    day1_pt2();
    return 0;
}

