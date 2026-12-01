#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static const char path[] = "data.txt";
enum { length = 1000 };

static int solve(int arr[]){
  FILE *fp = fopen(path, "r");
  if(fp == NULL){
    perror(path);
    return -1;
  }

  int num;
  int largest = 0, secondLargest = 0, thirdLargest = 0;
  while(fscanf(fp, "%d", &num) == 1){
    arr[num]++;
  }

  for(int i = 0; i < length; i++){
    if(arr[i] > arr[largest]){
      thirdLargest = secondLargest;
      secondLargest = largest;
      largest = i;
    }else if(arr[i] > arr[secondLargest]){
      thirdLargest = secondLargest;
      secondLargest = i;
    }else if(arr[i] > arr[thirdLargest]){
      thirdLargest = i;
    }
  }

  fclose(fp);
  return largest * secondLargest * thirdLargest;
}

int main(void){
  int arr[length] = {0};
  printf("Result = %d\n", solve(arr));
  return 0;
}
