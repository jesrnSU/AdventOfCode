#include "tools/input.h"
#include <stdio.h>
#include <stdlib.h>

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

typedef struct Location {
  int x;
  int y;
  struct Location *refer1;
  struct Location *refer2;
  enum { DIRECT, FROM, BETWEEN };

  struct Location *waiting[];
};

static const char DATA_PATH[] = "data2.txt";
static const size_t MAX_NR_LOCATIONS = 804; 

int main(void){
  
}


