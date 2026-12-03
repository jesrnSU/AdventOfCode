#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "tools/input.h"

int solveP1();

static const char input_path[] = "data2.txt";

int main(void){
  solveP1();
  return 0;
}

int solveP1(){
  size_t rows = 0, cols = 0;
  char **grid = read_file_grid(input_path, &rows, &cols);

  printf("Rows %zu Cols %zu\n", rows, cols);
  return 0;
}