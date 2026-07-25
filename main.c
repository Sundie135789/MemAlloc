#include <stdio.h>
#include <stdbool.h>
#include <string.h>
void viewMemory(int totalMem, int* memory, int lowerBound, int upperBound){
  int num;
  int index_in_line = 0;
  printf("%d: ", lowerBound);
  while(lowerBound < upperBound){
    if(index_in_line == 4){
      index_in_line = 0;
      printf("\n%d: ", lowerBound);
    }
    if(memory[lowerBound + index_in_line] == 0){
      printf("00 ");
    }else{
      printf("01 ");
    }
    index_in_line++;
    lowerBound++;
  }
  printf("\n");
}
void allocateMemory(int allocSize, int totalMem, int *memory, int pointer){
  printf("Allocated %d bytes from %d to %d\n", allocSize, pointer, pointer + allocSize);
  for(size_t i = 0;i < allocSize;i++){
    memory[pointer + i] = 1;
  }
  pointer += allocSize;
}
int main(){
  printf("Welcome to Memalloc v0.1\n");
  bool exit = false;
  int allocSize;
  int totalMem;
  printf("Total memory: ");
  scanf("%d", &totalMem);
  int memory[totalMem]; 
  for(size_t i = 0;i < totalMem - 1;i++){
    memory[i] = 0;
  }
  memory[totalMem-1] = '\0';
  int pointer = 0;
  char command[128];
  int lowerBound, upperBound;
  while(!exit){
    printf("> ");
    scanf(" %s", command);
    if(strcmp(command, "alloc") == 0){
      scanf(" %d", &allocSize);
      if(allocSize > totalMem){
        printf("You cannot allocate memory more than %d bytes!\n", totalMem);
        continue;
      }
      allocateMemory(allocSize, totalMem, memory, pointer);
    }else if(strcmp(command, "view") == 0){
      printf("Enter lower bound: ");
      scanf(" %d", &lowerBound);
      printf("\nEnter upper bound: ");
      scanf(" %d", &upperBound);
      printf("\n");
      viewMemory(totalMem, memory, lowerBound, upperBound);
    }else{
      printf(strcat(command, ": You can use only alloc or view!\n"));
    }
  }
  return 0;
}
