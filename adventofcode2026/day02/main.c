#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/*
  Part 1:
    uses distances between indexes in waypoints to calculate distance traveled. 
    r = 1, o = 2, y = 3... 
    r -> y is (3-1=2), also handles wraparound distances with abs().
  Part 2:
    Solution only reads data once and does calculations inplace instead of sorting or rereading data. 
*/

long solvePart1();
long solvePart2();
int waypointSwitchDistance(bool arr[], int length);

static const char path[] = "data.txt";
static const char waypoints[] = "roygbv";

int main(void){
  printf("Result [1] = %ld\n", solvePart1());
  printf("Result [2] = %ld\n", solvePart2());
  return 0;
}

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

  total += waypointSwitchDistance(arr, 6);
  fclose(fp);

  return total;
}

int waypointSwitchDistance(bool arr[], int length){
  const int baseVal = 5;
  int val = baseVal;
  int result = 0;

  for(int i = length - 1; i > 0; i--){
    if(arr[i]){
      result += val;
      val = baseVal;
    }else{
      val--;
    }
  }
  return result + 6;
}
