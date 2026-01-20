#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#include "core.c"

struct termios orig_termios;

void enableRawMode() {
  tcgetattr(STDIN_FILENO, &orig_termios);
  struct termios raw = orig_termios;
  raw.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void disableRawMode() { tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios); }

char getCharTerminal(void) {
  char c;
  read(STDIN_FILENO, &c, 1);
  return c;
}

char *getStrAllTodos(Todo *todos, int c, int sel_i) {
  char *out = malloc(c * SIZE);
  char *curr = malloc(SIZE);
  out[0] = '\0';
  strcat(out, "TODOS:\n");
  for (int i = 0; i < c; i++) {
    sprintf(curr, "%s[%s] | %s\n", (i == sel_i ? "--> " : ""),
            (todos[i].completed ? "x" : " "), todos[i].description);
    strcat(out, curr);
  }
  free(curr);
  return out;
}

char *getStrAllActions() {
  char *out = malloc(1024);
  out[0] = '\0';

  strcat(out, "Actions:\n");
  strcat(out, "[a] add\n");
  strcat(out, "[t] toggle status\n");
  strcat(out, "[r] remove\n");
  strcat(out, "[e] exit\n");
  strcat(out, "\n");
  strcat(out, "Navigations:\n");
  strcat(out, "[j] up\n");
  strcat(out, "[k] down\n");
  strcat(out, "[q] unselect\n");
  strcat(out, "\n");

  return out;
}

void flush() { printf("\e[1;1H\e[2J"); }

int main() {
  int cap = 4;
  int c = 0;
  int sel_i = -1;

  Todo *todos = initList("todos.txt", &c, &cap);
  if (!todos) {
    todos = malloc(cap * sizeof(Todo));
  }
  char *input = malloc(SIZE);

  enableRawMode();

  for (;;) {
    flush();

    char *allTodos = getStrAllTodos(todos, c, sel_i);
    printf("%s\n", allTodos);

    char *allActions = getStrAllActions();
    printf("%s\n", allActions);

    switch (getCharTerminal()) {
    case 'q': {
      sel_i = -1;
      break;
    }
    case 'j': {
      if (c == 0) {
        continue;
      } else if (sel_i == -1) {
        sel_i = 0;
      } else if (sel_i + 1 < c) {
        sel_i++;
      }
      break;
    };
    case 'k': {
      if (c == 0) {
        continue;
      } else if (sel_i == -1) {
        sel_i = c - 1;
      } else if (sel_i - 1 >= 0) {
        sel_i--;
      }
      break;
    }
    case 'a': {
      disableRawMode();
      printf("Add Todo:\n");
      fgets(input, SIZE, stdin);
      input[strcspn(input, "\n")] = '\0';

      addTodo(input, &todos, &c, &cap);
      enableRawMode();
      break;
    };
    case 't': {
      if (sel_i > -1) {
        switchStatus(todos, sel_i);
      }
      break;
    };
    case 'r': {
      if (sel_i > -1) {
        removeTodo(todos, &c, &sel_i);
      }
      break;
    };
    case 'e': {
      printf("program exits");
      disableRawMode();
      updateFile(todos, c);
      free(input);
      for (int i = 0; i < c; i++) {
        free(todos[i].description);
      }
      free(todos);
      return 0;
    };
    default: {
    }
    }

    free(allTodos);
    free(allActions);
  }
  free(input);
  for (int i = 0; i < c; i++) {
    free(todos[i].description);
  }
  free(todos);

  return 0;
}
