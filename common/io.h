#ifndef IO_H
#define IO_H
#include <stddef.h>

/* Wczytuje cały plik do bufora zakończonego '\0'.
   Zwraca NULL przy błędzie. Wywołujący zwalnia pamięć przez free(). */
char *aoc_read_file(const char *path, size_t *out_len);

#endif