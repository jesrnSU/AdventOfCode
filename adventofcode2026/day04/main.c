#include "tools/input.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool isPatternValid(int step, char line[], size_t length);

static const char input_path[] = "data.txt";

int main(void){
  FILE *fp = fopen(input_path, "r");
  char buffer[33];
  size_t line_length;;
  long result = 0;

  while(get_line_with_length(fp, buffer, sizeof(buffer), &line_length)){
    for(int i = 1; i <= line_length; i++){
      if(isPatternValid(i, buffer, line_length)){
        result += i;
        break;
      }
    }
  }

  fclose(fp);
  printf("Result: %ld\n", result);

  return 0;
}

bool isPatternValid(int step, char line[], size_t length){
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
