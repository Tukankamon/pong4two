#include "raylib.h"
#include "math.h"
#include "assert.h"
#include "stdlib.h"
#include "time.h"
#include "stdio.h"
#include "stdbool.h"  // Idk if this is necessary, maybe just use ints

#define WIDTH (800)
#define HEIGHT (450)
#define SPEED (5.0f)
#define BG_COLOR (RAYWHITE)
#define TEXT_COLOR (LIGHTGRAY)
#define FONT_SIZE (20)
#define PLAYER_COLOR (MAROON)
#define BALL_RADIUS (10)

const Vector2 centrePoint = {(float)WIDTH/2, (float)HEIGHT/2};

typedef struct {
  Vector2 pos;
  Vector2 orientation;
  int radius;
} Ball;

typedef struct {
  unsigned bounces;
  bool dead;
} State;
const State defaultState = {0, false};

float module (Vector2 v) {
  return sqrt(v.x * v.x + v.y * v.y);
}

void normalizeVec (Vector2 *v) {
  float mod = module(*v);
  v->x = v->x / mod;
  v->y = v->y / mod;
}

void moveBall (Ball* ball, int mult) {
  assert(module(ball->orientation)<=1); // compiletime error if not
  ball->pos.x += mult * SPEED * ball->orientation.x;
  ball->pos.y -= mult * SPEED * ball->orientation.y;
}

void wallBounce (Ball* ball, State* state){
  if (ball->pos.x >= WIDTH-BALL_RADIUS)
    ball->orientation.x *= -1;
  if (ball->pos.y <= BALL_RADIUS || ball->pos.y >= HEIGHT-BALL_RADIUS)
    ball->orientation.y *= -1;

  if (ball->pos.x <= BALL_RADIUS) state->dead = true;
  return;
}

// Will return the same thing if executed closely
// TODO have this prioritize horizontal movement
float randomFloat() {
  // Numbers between [-1, 1] \ 0
  float result;
  do {
    result =  2.0f * ((float)rand() / (float)RAND_MAX) - 1.0f;
  } while (result == 0);

  return result;
}

Rectangle buildRec (Vector2 pos, Vector2 size) {
  Rectangle result = {pos.x, pos.y, size.x, size.y};
  return result;
}

void paddleBounce (Ball* ball, Rectangle rec, State *state) {
  // TODO implement if it touches the top of the paddle
  if (CheckCollisionCircleRec(ball->pos, ball->radius, rec)) {
    ball->orientation.x *= -1;
    state->bounces += 1;
  }
}

void centreText(char* str, int fontSize, Color txtColor) {
    int textRadius = MeasureText(str, fontSize) / 2;
    DrawText(str, centrePoint.x - textRadius, centrePoint.y, fontSize, txtColor);
}

void snapPaddle(Vector2 *pos, Vector2 size) {
  if (pos->y < 0) pos->y = 0;
  else if (pos->y > HEIGHT - size.y) pos->y = HEIGHT - size.y;
}

void whileAlive(State* state) {
  Vector2 paddleSize = {20, 60};
  Vector2 paddlePos = {20, (float)HEIGHT/2 - paddleSize.y/2}; // Initial pos
  // Position is measured from the left so it needs to take in paddleSize
  Vector2 enemyPos = {WIDTH - 20 - paddleSize.x, (float)HEIGHT/2 - paddleSize.y/2};

  Vector2 ballOrientation = {randomFloat(), randomFloat() };
  normalizeVec(&ballOrientation);
  Ball ball = {centrePoint, ballOrientation, BALL_RADIUS};

  while(!WindowShouldClose() && state->dead == false)
  {
    // Controls are inverted for some reason
    if (IsKeyDown(KEY_UP)) enemyPos.y -= SPEED;
    else if (IsKeyDown(KEY_DOWN)) enemyPos.y += SPEED;

    if (IsKeyDown(KEY_W)) paddlePos.y -= SPEED;
    else if (IsKeyDown(KEY_S)) paddlePos.y += SPEED;

    if (IsKeyDown(KEY_K)) paddlePos.y -= SPEED;
    else if (IsKeyDown(KEY_J)) paddlePos.y += SPEED;

    snapPaddle(&paddlePos, paddleSize);
    snapPaddle(&enemyPos, paddleSize);

    int multiplier = state->bounces;
    if (multiplier >= 4) multiplier /= 4; // Progressive speed amp
    else multiplier = 1;
    
    moveBall(&ball, multiplier);
    wallBounce(&ball, state);
    // Maybe these two should be considered by the same function
    paddleBounce(&ball, buildRec(paddlePos, paddleSize), state);
    paddleBounce(&ball, buildRec(enemyPos, paddleSize), state);

    BeginDrawing();
    ClearBackground(BG_COLOR);
    char str[sizeof(state->bounces)];
    sprintf(str, "%u", state->bounces);
    DrawText(str, 190, 200, 20, TEXT_COLOR);

    DrawRectangleV(paddlePos, paddleSize, PLAYER_COLOR);
    DrawRectangleV(enemyPos, paddleSize, PLAYER_COLOR);
    DrawCircleV(ball.pos, ball.radius, PLAYER_COLOR);

    EndDrawing();
  }
}

void whileDead(State* state) {
  while(!WindowShouldClose() && state->dead == true) {
    if (IsKeyDown(KEY_SPACE)) *state = defaultState;
    BeginDrawing();
    ClearBackground(BG_COLOR);
    char str[50] = "DEAD! Press space to play again";
    centreText(str, FONT_SIZE, TEXT_COLOR);
    EndDrawing();
  }
}

int main() {
  State state = {0, false};
  srand(time(NULL)); // Seeding random numbers

  InitWindow(WIDTH, HEIGHT, "pong");
  SetTargetFPS(60);

  while(!WindowShouldClose()) {
    whileAlive(&state);
    whileDead(&state);
  }

  CloseWindow();
  return 0;
}
