#include "input.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int get_next_char(FILE *fp) {
  if (fp == NULL) {
    return EOF;
  }
  return fgetc(fp);
}

int peek_next_char(FILE *fp) {
  if (fp == NULL) {
    return EOF;
  }

  int ch = fgetc(fp);
  if (ch != EOF) {
    ungetc(ch, fp);
  }

  return ch;
}

bool get_word(FILE *fp, char *word, size_t size){
  if (fp == NULL || word == NULL || size == 0) {
    return false;
  }

  int ch;
  size_t i = 0;

  while((ch = fgetc(fp)) != EOF && isspace((unsigned char) ch)){}

  while(ch != EOF && !isspace((unsigned char) ch)){
    if(i < size - 1){
      word[i++] = (char) ch;
    }
    ch = fgetc(fp);
  }

  word[i] = '\0';
  return i > 0;
}

bool get_line(FILE *fp, char *buffer, size_t size) {
  size_t length;
  return get_line_with_length(fp, buffer, size, &length);
}

bool get_line_with_length(FILE *fp, char *buffer, size_t size, size_t *length) {
  if (fp == NULL || buffer == NULL || size < 2 || length == NULL) {
    return false;
  }

  if (fgets(buffer, size, fp) == NULL) {
    return false;
  }

  *length = strcspn(buffer, "\r\n");
  buffer[*length] = '\0';
  return true;
}

char *read_entire_file(const char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    return NULL;
  }

  fseek(fp, 0, SEEK_END);
  long length = ftell(fp);
  rewind(fp);

  if (length < 0) {
    fclose(fp);
    return NULL;
  }

  char *buffer = malloc(length + 1);
  if (buffer != NULL) {
    size_t bytes_read = fread(buffer, 1, length, fp);
    buffer[bytes_read] = '\0';
  }

  fclose(fp);
  return buffer;
}

char **read_file_grid(const char *filename, size_t *out_rows, size_t *out_cols) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    printf("Error\n");
    return NULL;
  }

  size_t cols = 0;
  int ch;
  while ((ch = fgetc(fp)) != EOF && ch != '\n') {
    cols++;
  }

  if (cols == 0) {
    fclose(fp);
    return NULL;
  }

  fseek(fp, 0, SEEK_END);
  long file_size = ftell(fp);
  rewind(fp);

  size_t rows = (file_size + 1) / (cols + 1);

  char **grid = malloc(rows * sizeof(char *));
  if (grid == NULL) {
    fclose(fp);
    return NULL;
  }

  for (size_t r = 0; r < rows; r++) {
    grid[r] = malloc(cols + 1);
    if (grid[r] == NULL) {
      free_grid(grid, r);
      fclose(fp);
      return NULL;
    }

    fread(grid[r], 1, cols, fp); 
    grid[r][cols] = '\0';        
    fgetc(fp); 
  }

  fclose(fp);
  if (out_rows){ *out_rows = rows; }
  if (out_cols) { *out_cols = cols; }
  return grid;
}

void free_grid(char **grid, size_t rows){
  if(grid == NULL) { return; }

  for(size_t i = 0; i < rows; i++){
    free(grid[i]);
  }

  free(grid);
}

long get_file_size(FILE *fp) {
  if (fp == NULL){ return -1; }

  long current_pos = ftell(fp); 
  fseek(fp, 0, SEEK_END);
  long size = ftell(fp);
  fseek(fp, current_pos, SEEK_SET); 

  return size;
}
