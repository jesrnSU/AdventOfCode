#include "tools/input.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
  Part 1
    Iterates through lines character by character while building a pattern from the ground up
    The pattern starts at one char and each failed match extends it with +1 char.
  Part 2
    Uses the exact same function as Part 1 to solve. 
    The only difference is that all lines are combined into one before calculating the result.
*/

long solve_p1();
long solve_p2();
bool is_pattern_valid(int step, char line[], size_t length);

static const char input_path[] = "data.txt";

int main(void){
  printf("Result P1: %ld\n", solve_p1());
  printf("Result P2: %ld\n", solve_p2());
  return 0;
}

long solve_p1(){
  FILE *fp = fopen(input_path, "r");
  char buffer[64];
  size_t line_length;;
  long result = 0;

  while(get_line_with_length(fp, buffer, sizeof(buffer), &line_length)){
    for(int i = 1; i <= line_length; i++){
      if(is_pattern_valid(i, buffer, line_length)){
        result += i;
        break;
      }
    }
  }

  fclose(fp);
  return result;
}

long solve_p2(){
  char *data = read_entire_file(input_path);
  char *write = data;
  size_t line_length = 0;
  long result = 0;

  for(const char *read = data; *read != '\0'; ++read){
    if(*read != '\r' && *read != '\n'){
      *write++ = *read;
    }
  }
  *write = '\0';
  line_length = strlen(data);

  for(int i = 1; i <= line_length; i++){
    if(is_pattern_valid(i, data, line_length)){
      result += i;
      break;
    }
  }

  free(data);
  return result;
}

bool is_pattern_valid(int step, char line[], size_t length){
  int pattern_length = step + 1;
  char pattern[pattern_length];
  memcpy(pattern, line, step);
  pattern[step] = '\0';

  for(int i = 0; i < length; i += step){
    for(int j = 0; j < step && i + j < length; j++){
      if(pattern[j] != line[i + j] && line[i + j] != '?'){
        if(pattern[j] == '?'){
          pattern[j] = line[i + j];
        }else{
          return false;
        }
      }
    }
  }
  return true;
}
