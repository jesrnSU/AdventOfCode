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

int calc_inside(Light *lights);

static const char input_path[] = "data.txt";
enum { MAX_LIGHT_ID = 2026 };

int main(void){
  solve_p1();
}

// Parses data and adds lights and their adjacent neighbours
// keeps track on the nr of neighbours so we can identify where the grid edges are.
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
          parsed_light->connections[parsed_light->nr_of_connections++] = light;

          printf(" [%d] <-> [%d]", parsed_light->id, light->id);
        }

        ptr = end_ptr;
      }
    }
  }

  fclose(fp);

  printf("%d\n", calc_inside(lights));

  return 1;
}

// Adds edges into a queue and removes edge lights while updating adjacent lights.
int calc_inside(Light *lights){
  Light *queue[MAX_LIGHT_ID];
  int front = 0;
  int rear = 0;
  int last_light_id = 0;

  for(int id = 1; id <= MAX_LIGHT_ID; id++){
    Light *light = &lights[id];
    if(light->id == 0){
      continue;
    }
    if(light->nr_of_connections < 4){
      queue[rear++] = light;
    }
  }

  while(front < rear){
    Light *light = queue[front++];

    while(light->nr_of_connections > 0){
      int last = --light->nr_of_connections;
      Light *neighbour = light->connections[last];
      light->connections[last] = NULL;

      int i = 0;
      while(neighbour->connections[i] != light){
        i++;
      }
      int neighbour_last = --neighbour->nr_of_connections;
      neighbour->connections[i] = neighbour->connections[neighbour_last];
      neighbour->connections[neighbour_last] = NULL;
      // Edge light detected, add to queue
      if(neighbour_last == 3){
        queue[rear++] = neighbour;
      }
    }
    last_light_id = light->id;
    light->id = 0;
  }

  return last_light_id;
}
