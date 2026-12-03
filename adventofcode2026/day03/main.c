#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "tools/input.h"

int main(void){
  FILE *fp = fopen("data.txt", "r");

  printf("%d", get_next_char(fp));

  fclose(fp);

  return 0;
}

int solveP1(){
  
}