// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "solution.h"
#include "io.h"

#ifndef AOC_INPUT_PATH
#define AOC_INPUT_PATH "input.txt"
#endif


double ms_since(struct timespec t0) {
    struct timespec t1;
    clock_gettime(CLOCK_MONOTONIC, &t1);

    return (t1.tv_sec - t0.tv_sec) * 1e3 + (t1.tv_nsec - t0.tv_nsec) / 1e6;
}

int main(int const argc, char const **argv) {
    const char *path = argc > 1 ? argv[1] : AOC_INPUT_PATH;
    char *input = aoc_read_file(path, NULL);
    if (!input) { perror(path); return 1; }

    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    int64_t const a = part1(input);
    printf("1: %lld\n[%.3f ms]\n", (long long)a, ms_since(t));

    clock_gettime(CLOCK_MONOTONIC, &t);
    int64_t const b = part2(input);
    printf("1: %lld\n[%.3f ms]\n", (long long)b, ms_since(t));

    free(input);
    return 0;
}