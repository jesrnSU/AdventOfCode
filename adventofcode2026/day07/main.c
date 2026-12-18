#include "tools/input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NR_LOCATIONS 804
#define MAX_WORD_LENGTH 16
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

static Location *locations[MAX_NR_LOCATIONS];
static int nr_locations = 0;

Location *add_waiting(Location *waiting, size_t len, Location loc);
Location *location_lookup(const char *target_id);
static enum Mode get_mode(const char *word);
static char *handle_direct(Location *current, const char *delims);
static char *handle_between(Location *current, const char *delims);

int main(void){
  solve_p1();
}

void solve_p1(){
  nr_locations = 0;

  FILE *fp = fopen(DATA_PATH, "r");
  char line[256];
  const char *delims = ", \t\r\n";

  while(get_line(fp, line, sizeof(line))){
    char *word = strtok(line, delims);
    Location current = {.id = *word, .mode = UNKNOWN};

    while(word != NULL){
      printf("%s\n", word);
      word = strtok(NULL, delims);

      switch(get_mode(word)){
        case DIRECT:
          word = handle_direct(&current, delims);
          break;
        case BETWEEN:
          word = handle_between(&current, delims);
          break;
        case FROM:
        case UNKNOWN:
          break;
      }
    }

    printf("\n");
  }
  
  fclose(fp);
}

static enum Mode get_mode(const char *word){
  if(strcmp(word, "at") == 0){
    return DIRECT;
  }else if(strcmp(word, "between") == 0){
    return BETWEEN;
  }else if(strcmp(word, "from") == 0){
    return FROM;
  }
  return UNKNOWN;
}

static char *handle_direct(Location *current, const char *delims){
  current->mode = DIRECT;
  char *word = strtok(NULL, delims);
  current->x = atoi(word);
  word = strtok(NULL, delims);
  current->y = atoi(word);
  return strtok(NULL, delims);
}

static char *handle_between(Location *current, const char *delims){
  current->mode = BETWEEN;
  char *word = strtok(NULL, delims);
  current->refer1 = location_lookup(word);
  if(current->refer1 == NULL){
    Location tmp = {.id = *word, .mode = UNKNOWN};
    locations[nr_locations++] = &tmp;
    tmp.waiting = add_waiting(tmp.waiting, tmp.waiting_len, *current);
    tmp.waiting_len++;
  }

  word = strtok(NULL, delims);
  word = strtok(NULL, delims);
  current->refer2 = location_lookup(word);
  if(current->refer2 == NULL){
    Location tmp = {.id = *word, .mode = UNKNOWN};
    locations[nr_locations++] = &tmp;
    tmp.waiting = add_waiting(tmp.waiting, tmp.waiting_len, *current);
    tmp.waiting_len++;
  }
  return word;
}

Location *location_lookup(const char *target_id){
  for(int i = 0; i < nr_locations; i++){
    if(target_id == locations[i]->id){
      return locations[i];
    }
  }
  return NULL;
}

Location *add_waiting(Location *waiting, size_t len, Location loc){
  waiting = realloc(waiting, (len + 1) * sizeof(Location));
  waiting[len] = loc;
  return waiting;
}




