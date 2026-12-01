#include <stdio.h>
#include <stdlib.h>

static const char path[] = "data.txt";
enum { length = 1000 };

static int solvePartTwo(int arr[]){
  FILE *fp = fopen(path, "r");
  if(fp == NULL){
    perror(path);
    return -1;
  }

  int num;
  int smallest = -1, secondSmallest = -1, thirdSmallest = -1;
  while(fscanf(fp, "%d", &num) == 1){
    arr[num]++;
  }

  for(int i = 0; i < length; i++){
    if(arr[i] == 0){
      continue;
    }
    else if(smallest == -1 || arr[i] < arr[smallest]){
      thirdSmallest = secondSmallest;
      secondSmallest = smallest;
      smallest = i;
    }else if(secondSmallest == -1 || arr[i] < arr[secondSmallest]){
      thirdSmallest = secondSmallest;
      secondSmallest = i;
    }else if(thirdSmallest == -1 || arr[i] < arr[thirdSmallest]){
      thirdSmallest = i;
    }
  }

  fclose(fp);
  return smallest * secondSmallest * thirdSmallest; 
}

static int solvePart1(int arr[]){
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
    if(arr[i] == 0){
      continue;
    }
    else if(arr[i] > arr[largest]){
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
  int arr2[length] = {0};
  printf("Result Part 1 = %d\n", solvePart1(arr));
  printf("Result Part 2 = %d\n", solvePartTwo(arr2));
  return 0;
}
