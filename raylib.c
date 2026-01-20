#include <raylib.h>
#include <stdbool.h>

#include "core.c"

typedef struct Button {
  Rectangle rect;
  Color color;
  Todo todo;
  bool selected;
} Button;

Button *initButtons(Todo *todos, int c) {
  Button *btns = malloc(c * sizeof(Button));

  for (int i = 0; i < c; i++) {
    btns[i].todo = todos[i];
    btns[i].color = GREEN;
    btns[i].selected = false;
  }

  return btns;
}

void updateBtnRects(Button *btns, int c, int width, int height) {
  // printf("height: %d\n", height);
  int gap = 20;
  height -= gap;

  int start = gap / 2;

  int x = 30;
  int y = start;

  int btnWidth = 160;
  int btnGap = 10;

  int btnHeight = (height - ((c - 1) * btnGap)) / c;
  // printf("btnHeight: %d\n", btnHeight);

  for (int i = 0; i < c; i++) {
    // printf("y: %d\n", y);
    btns[i].rect =
        (Rectangle){(float)x, (float)y, (float)btnWidth, (float)btnHeight};
    y += btnHeight + btnGap;
  }
}

bool isMouseOverBtn(Vector2 mousePos, Button btn) {
  return CheckCollisionPointRec(mousePos, btn.rect);
}

void updateSelected(Button *btns, int c) {
  Vector2 mousePos = GetMousePosition();
  for (int i = 0; i < c; i++) {
    if (isMouseOverBtn(mousePos, btns[i])) {
      btns[i].selected = true;
      btns[i].color = RED;
    } else {
      btns[i].selected = false;
      btns[i].color = GREEN;
    }
  }
}

void draw(Button *btns, int c) {
  BeginDrawing();
  ClearBackground(BLACK);

  for (int i = 0; i < c; i++) {
    DrawRectangle((int)btns[i].rect.x, (int)btns[i].rect.y,
                  (int)btns[i].rect.width, (int)btns[i].rect.height,
                  btns[i].color);
  }

  EndDrawing();
}

int main() {
  int cap = 4;
  int c = 0;
  int sel_id = -1;

  const int screenWidth = 800;
  const int screenHeight = 400;
  Todo *todos = initList("todos.txt", &c, &cap);
  Button *btns = initButtons(todos, c);

  // printf("count: %d\n", c);

  InitWindow(screenWidth, screenHeight, "");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    updateSelected(btns, c);
    updateBtnRects(btns, c, screenWidth, screenHeight);
    draw(btns, c);
  }

  freeTodos(todos, c);
  free(btns);

  CloseWindow();

  return 0;
}
