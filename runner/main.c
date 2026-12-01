#include <stdio.h>
#include <time.h>

double ms_since(struct timespec t0) {
    struct timespec t1;
    clock_gettime(CLOCK_MONOTONIC, &t1);

    return (t1.tv_sec - t0.tv_sec) * 1e3 + (t1.tv_nsec - t0.tv_nsec) / 1e6;
}

int main(int const argc, char const **argv) {
    const char *path = argc > 1 ? argv[1] : "input.txt";
}