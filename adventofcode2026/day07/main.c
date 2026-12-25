#include "tools/input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NR_LOCATIONS 900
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

    The main idea is that each location should know which locations are waiting on it
*/

/*
  Explanation: 
    Parses input and detects which mode every row has.
    DIRECT instantly sets status to SOLVED and adds coordinates.
    BETWEEN and FROM sets status to WAITING if they are waiting on another Location
    When a Location is updated it checks if any Locations are waiting on it and updates them.
    This works recursively until it can't update more locations. 
*/


enum Status{
  WAITING,
  SOLVED
};

enum Mode{
  UNKNOWN,
  DIRECT,
  FROM,
  BETWEEN
};

static const char *const mode_names[] = {
  [UNKNOWN] = "UNKNOWN",
  [DIRECT] = "DIRECT",
  [FROM] = "FROM",
  [BETWEEN] = "BETWEEN"
};

static const char *const status_names[] = {
  [WAITING] = "WAITING",
  [SOLVED] = "SOLVED"
};

typedef struct Location {
  char id[MAX_WORD_LENGTH];
  int x;
  int y;
  struct Location *refer1;
  struct Location *refer2;
  enum Mode mode;
  enum Status status;
  struct Location **waiting;
  size_t waiting_len;
} Location;

static const char DATA_PATH[] = "data.txt";
static Location *locations[MAX_NR_LOCATIONS];
static int nr_locations = 0;

void solve_p1();
void add_waiting(Location *waiting, Location *loc);
Location *location_lookup(const char *target_id);
static void try_solve(Location *current);
static void update_waiting(Location *current);
static enum Mode get_mode(const char *word);
static char *handle_direct(Location *current, const char *delims);
static char *handle_between(Location *current, const char *delims);
static char *handle_from(Location *current, const char *delims, char *word);
static void print_locations();

int main(void){
  solve_p1();
  print_locations();
}

void solve_p1(){
  nr_locations = 0;

  FILE *fp = fopen(DATA_PATH, "r");
  char line[256];
  const char *delims = ", \t\r\n";

  while(get_line(fp, line, sizeof(line))){
    char *word = strtok(line, delims);

    Location *current = location_lookup(word);
    if(current == NULL){
      current = calloc(1, sizeof(Location));
      current->status = WAITING;
      snprintf(current->id, sizeof(current->id), "%s", word); 
      locations[nr_locations++] = current;
    }

    while(word != NULL){
      word = strtok(NULL, delims);

      if(word != NULL && strcmp(word, "is") == 0){
        word = strtok(NULL, delims);

        switch(get_mode(word)){
          case DIRECT:
            word = handle_direct(current, delims);
            break;
          case BETWEEN:
            word = handle_between(current, delims);
            break;
          default:
            word = handle_from(current, delims, word);
            break;
        }
        try_solve(current);
      }
    }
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
    Location *tmp = calloc(1, sizeof(Location));
    tmp->status = WAITING;
    snprintf(tmp->id, sizeof(tmp->id), "%s", word);

    locations[nr_locations++] = tmp;
    current->refer1 = tmp;
  }
  
  word = strtok(NULL, delims);
  word = strtok(NULL, delims);

  current->refer2 = location_lookup(word);
  if(current->refer2 == NULL){
    Location *tmp = calloc(1, sizeof(Location));
    tmp->status = WAITING;
    snprintf(tmp->id, sizeof(tmp->id), "%s", word);

    locations[nr_locations++] = tmp;
    current->refer2 = tmp;
  }

  if(current->refer1->status == WAITING){
    add_waiting(current->refer1, current);
  }
  if(current->refer2 != current->refer1 && current->refer2->status == WAITING){
    add_waiting(current->refer2, current);
  }
  return word;
}

static char *handle_from(Location *current, const char *delims, char *word){
  printf("Reached FROM\n");
  current->mode = FROM;

  printf("%s\n", word);

  current->x = atoi(word); 
  word = strtok(NULL, delims);

  printf("%s\n", word);
  current->y = atoi(word);
  word = strtok(NULL, delims);
  word = strtok(NULL, delims);

  current->refer1 = location_lookup(word);
  if(current->refer1 == NULL){
    Location *tmp = calloc(1, sizeof(Location));
    tmp->status = WAITING;
    snprintf(tmp->id, sizeof(tmp->id), "%s", word);

    locations[nr_locations++] = tmp;
    current->refer1 = tmp;
  }

  if(current->refer1->status == WAITING){
    add_waiting(current->refer1, current);
  }

  printf("Ending FROM\n");
  return strtok(NULL, delims);

}

static void try_solve(Location *current){
  if(current->status == SOLVED || current->mode == UNKNOWN){
    return;
  }

  if(current->mode == FROM){
    if(current->refer1->status != SOLVED){
      return;
    }
    current->x += current->refer1->x;
    current->y += current->refer1->y;
  }else if(current->mode == BETWEEN){
    if(current->refer1->status != SOLVED || current->refer2->status != SOLVED){
      return;
    }
    current->x = (current->refer1->x + current->refer2->x) / 2;
    current->y = (current->refer1->y + current->refer2->y) / 2;
  }

  current->status = SOLVED;
  update_waiting(current);
}

static void update_waiting(Location *current){
  for(size_t i = 0; i < current->waiting_len; i++){
    try_solve(current->waiting[i]);
  }
}

static void print_locations(){
  for(int i = 0; i < nr_locations; i++){
    printf("%s [%d,%d] (%s) (%s) -> %s - %s\n",
      locations[i]->id,
      locations[i]->x,
      locations[i]->y,
      mode_names[locations[i]->mode],
      status_names[locations[i]->status],
      locations[i]->refer1 ? locations[i]->refer1->id : "NULL",
      locations[i]->refer2 ? locations[i]->refer2->id : "NULL");
  }
}

Location *location_lookup(const char *target_id){
  for(int i = 0; i < nr_locations; i++){
    if(strcmp(target_id, locations[i]->id) == 0){
      return locations[i];
    }
  }
  return NULL;
}

void add_waiting(Location *dependency, Location *dependent){
  dependent->status = WAITING;
  dependency->waiting = realloc(dependency->waiting, (dependency->waiting_len + 1) * sizeof(Location *));
  dependency->waiting[dependency->waiting_len++] = dependent;
}




