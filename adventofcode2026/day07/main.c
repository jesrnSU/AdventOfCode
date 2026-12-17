#include "tools/input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
  Initial brainstorm 
    2 collections of Location needed
    one for solved location and one for waiting locations
    when a location is solved, it should update every location that is waiting on it

    A location can be a direct position (DIRECT) 
    be dependent on 1 location (FROM)
    dependent on 2 locations (BETWEEN)

    Upd: A location can have a list with every location waiting on it?

*/

static const char DATA_PATH[] = "data2.txt";
static const size_t MAX_NR_LOCATIONS = 804; 
static const size_t MAX_WORD_LENGTH = 16;

void solve_p1();

enum Mode{
  UNKNOWN,
  DIRECT,
  FROM,
  BETWEEN
};

typedef struct Location {
  char id[MAX_WORD_LENGTH];
  int x;
  int y;
  struct Location *refer1;
  struct Location *refer2;
  enum Mode mode;

  struct Location *waiting;
  size_t waiting_len;
} Location;

Location *add_waiting(Location *waiting, size_t len, Location loc);

int main(void){
  solve_p1();
}

void solve_p1(){
  Location *locations[MAX_NR_LOCATIONS];
  int nr_locations = 0;

  FILE *fp = fopen(DATA_PATH, "r");
  char line[256];
  const char *delims = ", \t\r\n";
  char *word;

  while(get_line(fp, line, sizeof(line))){
    word = strtok(line, delims);
    Location current = {.id = word, .mode = UNKNOWN};

    while(word != NULL){
      printf("%s\n", word);
      word = strtok(NULL, delims);

      if(word == "at"){
        current.mode = DIRECT;
        word = strtok(NULL, delims);
        current.x = atoi(word);
        word = strtok(NULL, delims);
        current.y = atoi(word);
        word = strtok(NULL, delims);
      }else if(word == "between"){
        current.mode = BETWEEN;
        word = strtok(NULL, delims);
        current.refer1 = location_lookup(locations, nr_locations, word);
        if(current.refer1 == NULL){
          Location tmp1 = {.id = word, .mode = UNKNOWN};
          locations[nr_locations++] = &tmp1;
          tmp1.waiting = add_waiting(tmp1.waiting, tmp1.waiting_len, current);
          tmp1.waiting_len++;

        }

        word = strtok(NULL, delims);
        word = strtok(NULL, delims);
        current.refer2 = location_lookup(locations, nr_locations, word);


      }
    }

    printf("\n");
  }
  
  fclose(fp);
}

Location *location_lookup(Location *locations, size_t len, const char *target_id){

}

Location *add_waiting(Location *waiting, size_t len, Location loc){
  waiting = realloc(waiting, (len + 1) * sizeof(Location));
  waiting[len] = loc;
  return waiting;
}




