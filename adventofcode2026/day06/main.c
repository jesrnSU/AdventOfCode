#include "tools/input.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Light{
  int id;
  int nr_of_connections;
  Light connections[];
} Light;

static const char input_path[] = "data2.txt";

int main(void){

}

int solve_p1(){
  FILE *fp = fopen(input_path, "r");
  int ch;
  int digit;
  int first_digit;
  size_t size = 64;
  size_t length;
  char buffer[size];
  char *ptr = buffer;
  char *end_ptr;
  

  while(get_line_with_length(fp, buffer, size, &length)){
    while(*ptr != '\0'){
      int val = strtol(ptr, end_ptr, 10);

      if(ptr == end_ptr){
        ptr++;
      }else{

      }
    }
  }

}