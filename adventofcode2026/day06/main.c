#include "tools/input.h"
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
  struct Light *connections[4];
} Light;

static const char input_path[] = "data2.txt";
enum { MAX_LIGHT_ID = 2026 };

int main(void){
  solve_p1();
}

int solve_p1(){
  FILE *fp = fopen(input_path, "r");
  Light lights[MAX_LIGHT_ID + 1] = {0};
  size_t size = 64;
  size_t length;
  char buffer[size];

  while(get_line_with_length(fp, buffer, size, &length)){
    char *ptr = buffer;
    char *end_ptr;
    Light *light = NULL;
    printf("\n");

    while(*ptr != '\0'){
      long val = strtol(ptr, &end_ptr, 10);

      if(ptr == end_ptr){
        ptr++;
      }else{
        int id = abs((int)val);
        Light *parsed_light = &lights[id];
        parsed_light->id = id;

        if(light == NULL){
          light = parsed_light;
          printf("[ L = %d ]", light->id);
        }else{
          light->connections[light->nr_of_connections++] = parsed_light;
          printf(" [%d] ", parsed_light->id);
        }
        ptr = end_ptr;
      }
    }
  }
  fclose(fp);
  return 1;
}
