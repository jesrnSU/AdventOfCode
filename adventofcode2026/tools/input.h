#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include <stdbool.h>

int get_next_char(FILE *fp);
int peek_next_char(FILE *fp);
bool get_line(FILE *fp, char *buffer, size_t size);
/* Requires at least two buffer bytes and sets length to the trimmed byte count on success. */
bool get_line_with_length(FILE *fp, char *buffer, size_t size, size_t *length);
char *read_entire_file(const char *filename);
long get_file_size(FILE *fp);
char **read_file_grid(const char *filename, size_t *out_rows, size_t *out_cols);
void free_grid(char **grid, size_t rows);
bool get_word(FILE *fp, char *word, size_t size);

#endif
