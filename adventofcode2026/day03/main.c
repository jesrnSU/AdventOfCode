#include "tools/input.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
  Part1
    Collects corner indexes from a row and uses them to check the bottom 2
  corners. 
  Part2 (keeping track notes)
    Should identify the top-left corner of a square. 
    Every corner that is not on the last column can be a top-left candidate.
    From top-left corner, it should find every top-right candidate.
    Every top-right candidate must be in a higher column.
    Finding top-left and top-right means both bottom corners can be found in 0(1)

    Ex: 
      Top left:   Row = 1, Col = 3 => [1,3]
      Top right:  Row = 2, Col = 6 => [2,6]

      Bot right:  Row = 2 + (6 - 3), Col = 6 + (1 - 2) => [5,5]
      Bot left:   Row = 1 + (6 - 3), Col = 3 + (1 - 2) => [4,2]

      If all 4 pos is a # in the grid. Its a valid square.
*/

struct Pos{
  int row;
  int col;
};

int solveP1();
int solveP2();
int get_valid_squares(struct Pos top_left_corner, char **grid, size_t rows, size_t cols);
bool corner_lookup(struct Pos tl_corner, size_t tr_row, size_t tr_col, char **grid, size_t rows, size_t cols);

static const char input_path[] = "data.txt";

int main(void) {
  printf("P1 : %d\n", solveP1());
  printf("P2 : %d\n", solveP2());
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
  int result = 0;
  size_t rows, cols;
  char **grid = read_file_grid(input_path, &rows, &cols);
  rows -= 1;
  cols -= 1;

  for (size_t r = 0; r < rows; r++) {
    for (size_t c = 0; c < cols; c++) {
      if (grid[r][c] == '#') {
        struct Pos top_left_corner = {r, c};
        result += get_valid_squares(top_left_corner, grid, rows + 1, cols + 1);
      }
    }
  }
  return result;
}

int get_valid_squares(struct Pos top_left_corner, char **grid, size_t rows, size_t cols){
  int nr_valid_squares = 0;

  for(size_t i = top_left_corner.row; i < rows; i++){
    for(size_t j = top_left_corner.col + 1; j < cols; j++){
      if(grid[i][j] == '#' && corner_lookup(top_left_corner, i, j, grid, rows, cols)){
        nr_valid_squares++;
      }
    }
  }
  return nr_valid_squares;
}

bool corner_lookup(struct Pos tl_corner, size_t tr_row, size_t tr_col, char **grid, size_t rows, size_t cols){
  struct Pos tr_corner = {tr_row, tr_col};
  struct Pos br_corner = {tr_corner.row + (tr_corner.col - tl_corner.col), tr_corner.col + (tl_corner.row - tr_corner.row)};
  struct Pos bl_corner = {tl_corner.row + (tr_corner.col - tl_corner.col), tl_corner.col + (tl_corner.row - tr_corner.row)};

  // Check br_corner grid boundaries
  if(br_corner.row < 0 || br_corner.col < 0 || (size_t)br_corner.row >= rows || (size_t)br_corner.col >= cols){
    return false;
  }

  // Check bl_corner grid boundaries
  if(bl_corner.row < 0 || bl_corner.col < 0 || (size_t)bl_corner.row >= rows || (size_t)bl_corner.col >= cols){
    return false;
  }

  return grid[br_corner.row][br_corner.col] == '#' && grid[bl_corner.row][bl_corner.col] == '#';
}
