#include "input.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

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

bool get_line(FILE *fp, char *buffer, size_t size) {
  if (fp == NULL || buffer == NULL || size == 0) {
    return false;
  }

  if (fgets(buffer, size, fp) == NULL) {
    return false; 
  }

  buffer[strcspn(buffer, "\r\n")] = '\0';
  return true;
}

char *read_entire_file(const char *filename) {
  FILE *fp = fopen(filename, "rb"); 
  if (fp == NULL){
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

long get_file_size(FILE *fp) {
  if (fp == NULL)
    return -1;

  long current_pos = ftell(fp); // Save current position
  fseek(fp, 0, SEEK_END);
  long size = ftell(fp);
  fseek(fp, current_pos, SEEK_SET); // Restore position

  return size;
}