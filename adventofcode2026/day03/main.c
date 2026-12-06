#include "tools/input.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
  Part1
    Collects corner indexes from a row and uses them to check the bottom 2
  corners. Part2

*/

int solveP1();
int solveP2();

static const char input_path[] = "data.txt";

int main(void) {
  printf("P1 : %d\n", solveP1());
  return 0;
}

int solveP1() {
  size_t rows = 0, cols = 0;
  char **grid = read_file_grid(input_path, &rows, &cols);

  int nr_squares = 0;
  size_t corners[cols];
  size_t found_corners;

  for (size_t r = 0; r < rows; r++) {
    found_corners = 0;
    for (size_t c = 0; c < cols; c++) {
      if (grid[r][c] == '#') {
        corners[found_corners++] = c;
      }
    }

    for (size_t i = 0; i < found_corners; i++) {
      for (size_t j = i + 1; j < found_corners; j++) {
        size_t dist = corners[j] - corners[i];
        // check vertical outofbounds
        if (r + dist >= rows) {
          break;
        }

        // check bottom corners
        if (grid[r + dist][corners[i]] == '#' &&
            grid[r + dist][corners[j]] == '#') {
          nr_squares++;
        }
      }
    }
  }

  free_grid(grid, rows);
  return nr_squares;
}

int solveP2() {
  size_t rows = 0, cols = 0;
  char **grid = read_file_grid(input_path, &rows, &cols);

  int nr_squares = 0;
  size_t corners[cols];
  size_t found_corners;

  for (size_t r = 0; r < rows; r++) {
    found_corners = 0;
    for (size_t c = 0; c < cols; c++) {
      if (grid[r][c] == '#') {
        corners[found_corners++] = c;
      }
    }
  }
}

int checkValidSquares(size_t corners[], size_t nr_of_corners, char **grid) {
  for (size_t i = 0; i < nr_of_corners; i++) {
    for (size_t j = i + 1; j < nr_of_corners; j++) {
      size_t dist = corners[j] - corners[i];

    }
  }
}