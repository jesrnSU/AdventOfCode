#include "tools/input.h"
#include <stdio.h>
#include <ctype.h>

enum Operation{
  NONE = -1,
  APPEND,
  MULT,
  DIV,
  REPLACE,
  OCT,
  REM
};

struct Button{
  int val1;
  enum Operation op;
  int val2;
};

long solve_p1(struct Button buttons[]);
struct Button get_button(FILE *fp);
const char* operation_to_string(enum Operation op);
static const char input_path[] = "data.txt";

int main(void){
  FILE *fp = fopen(input_path, "r");
  struct Button buttons[20];
  int ch;
  size_t index = 0;

  while((ch = get_next_char(fp)) != EOF){
    if(ch != '['){
      continue;
    }
    buttons[index] = get_button(fp); 
    printf("%d | %s | %d\n", buttons[index].val1, operation_to_string(buttons[index].op), buttons[index].val2);
    index++;
  }
  printf("Result P1: %ld\n", solve_p1(buttons));

  fclose(fp);

  return 0;
}

long solve_p1(struct Button buttons[]){
  

}

struct Button get_button(FILE *fp){
  int ch;
  struct Button button = {-1, NONE, -1};

  while((ch = peek_next_char(fp)) != ']'){
    if(isdigit(ch)){
      int digit;
      fscanf(fp, "%d", &digit);

      if(button.val1 == -1){
        button.val1 = digit;
      }else{
        button.val2 = digit;
      }
    }else if(button.op == NONE){
      ch = get_next_char(fp);
      if(ch == '*'){
        button.op = MULT;
      }else if(ch == '/'){
        button.op = DIV;
      }else if(ch == '-'){
        button.op = REPLACE;
      }else if(ch == 'o'){
        button.op = OCT;
      }else if(ch == 'b'){
        button.op = REM;
      }
    }else{
      get_next_char(fp);
    }
  }
  get_next_char(fp);

  if(button.op == NONE && button.val1 != -1){
    button.op = APPEND;
  }
  return button;
}

const char* operation_to_string(enum Operation op) {
    switch (op) {
        case APPEND:  return "APPEND";
        case MULT:    return "MULT";
        case DIV:     return "DIV";
        case REPLACE: return "REPLACE";
        case OCT:     return "OCT";
        case REM:     return "REM";
        case NONE:    return "N/A";
        default:      return "UNKNOWN";
    }
}
