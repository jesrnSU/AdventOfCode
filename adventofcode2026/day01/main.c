#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define LENGTH 1000

static const char path[] = "data.txt";

static bool isGreater(int a, int b){
  return a > b;
}

static bool isLesser(int a, int b){
  return a < b;
}

static int solve(int arr[], const int length, bool (*cmp)(int, int)){
  int num;
  int x1 = -1, x2 = -1, x3 = -1;
  FILE *fp = fopen(path, "r");

  if(fp == NULL){ perror(path); return -1; }

  while(fscanf(fp, "%d", &num) == 1){ arr[num]++; }

  fclose(fp);

  for(int i = 0; i < length; i++){
    if(arr[i] == 0){
      continue;
    }else if(x1 == -1 || cmp(arr[i], arr[x1])){
      x3 = x2;
      x2 = x1;
      x1 = i;
    }else if(x2 == -1 || cmp(arr[i], arr[x2])){
      x3 = x2; 
      x2 = i;
    }else if(x3 == -1 || cmp(arr[i], arr[x3])){
      x3 = i;
    }
  }

  return x1 * x2 * x3;
}

int main(void){
  int arr[LENGTH] = {0};
  int arr2[LENGTH] = {0};

  printf("Result 1 = %d\n", solve(arr, LENGTH, isGreater));
  printf("Result 2 = %d\n", solve(arr2, LENGTH, isLesser));

  return 0;
}
