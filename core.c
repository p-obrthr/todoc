#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

#define SIZE 128

typedef struct {
  char *description;
  bool completed;
} Todo;

struct termios orig_termios;

void addTodo(const char *description, Todo **todos, int *c, int *cap) {
  if (*c >= *cap) {
    *cap *= 2;
    Todo *todos_tmp = realloc(*todos, *cap * sizeof(Todo));
    if (todos_tmp == NULL) {
      return;
    }
    *todos = todos_tmp;
  }
  int i = (*c)++;

  (*todos)[i].completed = false;
  (*todos)[i].description = malloc(SIZE);

  strcpy((*todos)[i].description, description);
}

void removeTodo(Todo *todos, int *c, int *sel_i) {
  memmove(&todos[*sel_i], &todos[*sel_i + 1], (*c - *sel_i - 1) * sizeof(Todo));

  (*c)--;

  if (*c == 0) {
    *sel_i = -1;
  } else if (*sel_i >= *c) {
    (*sel_i)--;
  }
}

void switchStatus(Todo *todos, int sel_i) {
  todos[sel_i].completed = !todos[sel_i].completed;
}

Todo *initList(const char *filename, int *c, int *cap) {
  Todo *todos = malloc((*cap) * sizeof(Todo));
  if (!todos) {
    return NULL;
  }

  FILE *fptr = fopen(filename, "r");
  if (!fptr) {
    return todos;
  }

  char *line = malloc(SIZE);

  while (fgets(line, SIZE, fptr)) {
    if (*c >= *cap) {
      *cap *= 2;
      Todo *todos_tmp = realloc(todos, (*cap) * sizeof(Todo));
      if (todos_tmp == NULL) {
        free(todos);
        return NULL;
      }
      todos = todos_tmp;
    }

    char status;
    todos[*c].description = malloc(SIZE);

    if (sscanf(line, "[%c] %127[^\n]", &status, todos[*c].description) == 2) {
      todos[*c].completed = (status == 'x');
      (*c)++;
    }
  }
  fclose(fptr);
  free(line);
  return todos;
}

void updateFile(Todo *todos, int c) {
  FILE *fptr = fopen("todos.txt", "w");
  if (!fptr) {
    printf("error fopen");
    return;
  }

  for (int i = 0; i < c; i++) {
    Todo todo = todos[i];
    fprintf(fptr, "[%c] %s\n", todo.completed ? 'x' : ' ', todo.description);
  }

  fclose(fptr);
}

void freeTodos(Todo *todos, int c) {
  for (int i = 0; i < c; i++) {
    free(todos[i].description);
  }
  free(todos);
}
