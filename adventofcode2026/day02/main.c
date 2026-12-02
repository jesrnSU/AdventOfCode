#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char path[] = "data.txt";
static const char waypoints[] = "roygbv";

long solvePart1(){
  FILE *fp = fopen(path, "r");

  int ch;
  int nextColor;
  int currentColor = 1;
  long total = 0;
  const char *match;

  while ((ch = fgetc(fp)) != EOF){
    match = strchr(waypoints, ch);  
    if(match == NULL) { continue; }
    nextColor = (int) (match - waypoints) + 1;

    if(nextColor > currentColor){
      total += nextColor - currentColor;        
    }else{
      total += abs(currentColor - 6) + nextColor;
    }

    currentColor = nextColor;
  }

  fclose(fp);
  return total;
}

int main(void){
  printf("Result = %ld\n", solvePart1());
}