#include <raylib.h>
#include <stdbool.h>

#include "core.c"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 400
#define FONT_SIZE 14
#define GAP 20
#define MAX_INPUT_CHARS 128

typedef struct Button {
  Rectangle rect;
  Color color;
  Todo todo;
  bool selected;
} Button;

typedef struct InputBox {
  Rectangle rect;
  char *text;
  int letterCount;
  bool mouseOnText;
  int framesCounter;
} InputBox;

InputBox initInputBox() {
  InputBox box = {0};

  float height = 40;
  float width = 160;
  float x = SCREEN_WIDTH - GAP - width;
  float y = GAP;

  box.rect = (Rectangle){x, y, width, height};
  box.text = malloc(MAX_INPUT_CHARS);
  box.text[0] = '\0';
  box.letterCount = 0;
  box.mouseOnText = false;
  box.framesCounter = 0;
  return box;
}

Button *initButtons(Todo *todos, int c) {
  Button *btns = malloc(c * sizeof(Button));

  for (int i = 0; i < c; i++) {
    btns[i].todo = todos[i];
    btns[i].color = GREEN;
    btns[i].selected = false;
  }

  return btns;
}

bool updateInputBox(InputBox *box) {
  if (CheckCollisionPointRec(GetMousePosition(), box->rect))
    box->mouseOnText = true;
  else
    box->mouseOnText = false;

  if (box->mouseOnText) {
    SetMouseCursor(MOUSE_CURSOR_IBEAM);

    int key = GetCharPressed();
    while (key > 0) {
      if ((key >= 32) && (key <= 125) && (box->letterCount < MAX_INPUT_CHARS)) {
        box->text[box->letterCount] = (char)key;
        box->text[box->letterCount + 1] = '\0';
        box->letterCount++;
      }
      key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE)) {
      box->letterCount--;
      if (box->letterCount < 0) {
        box->letterCount = 0;
      }
      box->text[box->letterCount] = '\0';
    }

    if (IsKeyPressed(KEY_ENTER)) {
      return true;
    }
  } else {
    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
  }

  if (box->mouseOnText) {
    box->framesCounter++;
  } else {
    box->framesCounter = 0;
  }
  return false;
}

void drawInputBox(InputBox box) {
  DrawRectangleRec(box.rect, LIGHTGRAY);

  if (box.mouseOnText) {
    DrawRectangleLines(box.rect.x, box.rect.y, box.rect.width, box.rect.height,
                       RED);
  } else {
    DrawRectangleLines(box.rect.x, box.rect.y, box.rect.width, box.rect.height,
                       DARKGRAY);
  }

  DrawText(box.text, box.rect.x + 5, box.rect.y + 8, FONT_SIZE, BLACK);

  if (box.mouseOnText && box.letterCount < MAX_INPUT_CHARS) {
    return;
  }
  if (((box.framesCounter / FONT_SIZE) % 2) == 0) {
    DrawText("_", box.rect.x + 8 + MeasureText(box.text, FONT_SIZE),
             box.rect.y + 12, FONT_SIZE, BLACK);
  }
}

void updateBtnRects(Button *btns, int c) {
  int height = SCREEN_HEIGHT - GAP;

  int start = GAP / 2;

  int x = 30;
  int y = start;

  int btnWidth = 160;
  int btnGap = GAP / 2;

  int btnHeight = (height - ((c - 1) * btnGap)) / c;
  // printf("btnHeight: %d\n", btnHeight);

  for (int i = 0; i < c; i++) {
    // printf("y: %d\n", y);

    btns[i].rect = (Rectangle){
        (float)x, (float)y,
        (float)MeasureText(btns[i].todo.description, FONT_SIZE) + GAP,
        (float)btnHeight};
    y += btnHeight + btnGap;
  }
}

bool isMouseOverBtn(Vector2 mousePos, Button btn) {
  return CheckCollisionPointRec(mousePos, btn.rect);
}

void updateSelected(Button *btns, int c) {
  Vector2 mousePos = GetMousePosition();

  if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
    for (int i = 0; i < c; i++) {
      if (isMouseOverBtn(mousePos, btns[i])) {
        btns[i].todo.completed = !btns[i].todo.completed;
        break;
      }
    }
  }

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

void drawButtons(Button *btns, int c) {
  for (int i = 0; i < c; i++) {
    DrawRectangle((int)btns[i].rect.x, (int)btns[i].rect.y,
                  (int)btns[i].rect.width, (int)btns[i].rect.height,
                  btns[i].color);

    DrawText(btns[i].todo.description, (float)GAP / 2 + btns[i].rect.x,
             btns[i].rect.y + btns[i].rect.height / 2 - (float)FONT_SIZE / 2,
             FONT_SIZE, WHITE);

    int y = btns[i].rect.y + btns[i].rect.height / 2;

    if (btns[i].todo.completed == true) {
      DrawLineEx((Vector2){btns[i].rect.x, y},
                 (Vector2){btns[i].rect.x + btns[i].rect.width, y}, 2.0f, BLUE);
    }
  }
}

void draw(Button *btns, int c, InputBox inpBox) {
  BeginDrawing();
  ClearBackground(BLACK);
  drawButtons(btns, c);
  drawInputBox(inpBox);
  EndDrawing();
}

int main() {
  int cap = 4;
  int c = 0;
  int sel_id = -1;

  Todo *todos = initList("todos.txt", &c, &cap);
  Button *btns = initButtons(todos, c);
  InputBox input = initInputBox();

  // printf("count: %d\n", c);

  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    if (updateInputBox(&input)) {
      addTodo(input.text, &todos, &c, &cap);
      free(input.text);
      input = initInputBox();
      btns = initButtons(todos, c);
    }
    if (c > 0) {
      updateSelected(btns, c);
      updateBtnRects(btns, c);
    }
    draw(btns, c, input);
  }

  updateFile(todos, c);
  freeTodos(todos, c);
  free(btns);
  free(input.text);

  CloseWindow();

  return 0;
}
