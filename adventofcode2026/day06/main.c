#include "tools/input.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

/*
  Thoughts reminder
    Every light with only 2 neighbours is a corner.
    3 neighbours -> Edge
    4 neighbours -> Inside
*/

int solve_p1();

typedef struct Light{
  int id;
  int nr_of_connections;
  int connections[4];
} Light;

static const char input_path[] = "data2.txt";
static const int MAX_LIGHTS = 1600;

int main(void){
  solve_p1();
}

int solve_p1(){
  FILE *fp = fopen(input_path, "r");
  Light lights[MAX_LIGHTS];
  int ch;
  int digit = 0;
  int index_lights = -1;
  size_t size = 64;
  size_t length;
  char buffer[size];

  while(get_line_with_length(fp, buffer, size, &length)){
    char *ptr = buffer;
    char *end_ptr;
    digit = 0;
    index_lights++;
    printf("\n");

    while(*ptr != '\0'){
      int val = strtol(ptr, &end_ptr, 10);

      if(ptr == end_ptr){
        ptr++;
      }else{
        if(digit == 0){
          printf("[ L = %d ]", val);
          digit = val;
          Light light = {val, 0};
          lights[index_lights] = light;
        }else{
          lights[index_lights].connections[lights[index_lights].nr_of_connections++] = abs(val);
          printf(" [%d] ", abs(val));
        }
        ptr = end_ptr;
      }
    }
  }
  return 1;
}