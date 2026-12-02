#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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

long solvePart2(){
  FILE *fp = fopen(path, "r");

  bool arr[6] = {false};
  int ch;
  int nextColor;
  long total = 0;
  const char *match;

  while((ch = fgetc(fp)) != EOF){
    match = strchr(waypoints, ch); 
    if(match == NULL) { continue; }
    nextColor = (int) (match - waypoints);

    if(!arr[nextColor]){
      arr[nextColor] = true;
    }else{
      total += 6; 
    }
  }
  fclose(fp);

  return total;
}

int furthestDistanceTotal(bool arr[], int length){
  for(int i = length; i > 0; i--){
    if(arr[i]){
      
    }
    
  }
}

int main(void){
  printf("Result [1] = %ld\n", solvePart1());
  printf("Result [2] = %ld\n", solvePart2());
}