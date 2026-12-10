#include "tools/input.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

enum Operation { NONE = -1, APPEND, MULT, DIV, REPLACE, OCT, REM };

struct Button {
  int val1;
  enum Operation op;
  int val2;
};

struct Node {
  struct Button current;
  struct Button next;
  int depth;
  int displayed_val;
};

void print_visited();
void dfs(int display, struct Button buttons[], int length, int depth);
long solve_p1(struct Button buttons[], int nr_buttons);
struct Button get_button(FILE *fp);
const char *operation_to_string(enum Operation op);
int press_button(int display, struct Button button);
static bool contains(int val);
static const char input_path[] = "data.txt";
enum { visited_length = 100 };
static int visited[visited_length];
static int nr_visited;

int main(void) {
  FILE *fp = fopen(input_path, "r");
  struct Button buttons[20];
  int ch;
  size_t index = 0;
  int result = 0;

  while ((ch = get_next_char(fp)) != EOF) {
    if (ch != '[') {
      continue;
    }
    buttons[index] = get_button(fp);
    printf("%d | %s | %d\n", buttons[index].val1, operation_to_string(buttons[index].op), buttons[index].val2);
    index++;
  }
  int nr_unique_values = solve_p1(buttons, index);

  for(int i = 0; i < nr_unique_values; i++){
    result += visited[i];
  }

  printf("Result : %d\n", result);

  fclose(fp);

  return 0;
}

long solve_p1(struct Button buttons[], int nr_buttons) {
  visited[0] = 0;
  nr_visited = 1;

  int next = 0;

  for (int presses = 0; presses < 3 && next < nr_visited; presses++) {
    int level_end = nr_visited;

    while (next < level_end) {
      int display = visited[next++];

      for (int i = 0; i < nr_buttons; i++) {
        int new_val = press_button(display, buttons[i]);

        if (!contains(new_val)) {
          visited[nr_visited++] = new_val;
        }
      }
    }
  }
  return nr_visited;
}

static bool contains(int val) {
  for (int i = 0; i < nr_visited; i++) {
    if (val == visited[i]) {
      return true;
    }
  }
  return false;
}

int press_button(int display, struct Button button) {
  switch (button.op) {
  case APPEND: {
    int suffix = button.val1;
    int factor = 10;

    for (int n = suffix; n >= 10; n /= 10) {
      factor *= 10;
    }

    return display * factor + suffix;
  }
  case MULT:
    return display * button.val1;
  case DIV:
    return display / button.val1;
  case REPLACE: {
    int index = 0;
    char curr;
    char digits[32];
    snprintf(digits, sizeof digits, "%d", display);

    while ((curr = digits[index]) != '\0') {
      if (curr == '0' + button.val1) {
        digits[index] = '0' + button.val2;
      }
      index++;
    }
    return atoi(digits);
  }
  case OCT: {
    char digits[32];
    snprintf(digits, sizeof(digits), "%o", (unsigned int)display);
    return atoi(digits);
  }
  case REM: {
    return display / 10;
  }
  case NONE:
    break;
  }

  return display;
}

struct Button get_button(FILE *fp) {
  int ch;
  struct Button button = {-1, NONE, -1};

  while ((ch = peek_next_char(fp)) != ']') {
    if (isdigit(ch)) {
      int digit;
      fscanf(fp, "%d", &digit);

      if (button.val1 == -1) {
        button.val1 = digit;
      } else {
        button.val2 = digit;
      }
    } else if (button.op == NONE) {
      ch = get_next_char(fp);
      if (ch == '*') {
        button.op = MULT;
      } else if (ch == '/') {
        button.op = DIV;
      } else if (ch == '-') {
        button.op = REPLACE;
      } else if (ch == 'o') {
        button.op = OCT;
      } else if (ch == 'b') {
        button.op = REM;
      }
    } else {
      get_next_char(fp);
    }
  }
  get_next_char(fp);

  if (button.op == NONE && button.val1 != -1) {
    button.op = APPEND;
  }
  return button;
}

const char *operation_to_string(enum Operation op) {
  switch (op) {
  case APPEND:
    return "APPEND";
  case MULT:
    return "MULT";
  case DIV:
    return "DIV";
  case REPLACE:
    return "REPLACE";
  case OCT:
    return "OCT";
  case REM:
    return "REM";
  case NONE:
    return "N/A";
  default:
    return "UNKNOWN";
  }
}

void print_visited() {
  for (int i = 0; i < nr_visited; i++) {
    printf("%d = %d\n", i, visited[i]);
  }
}