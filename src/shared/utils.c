#include "utils.h"
#include "raylib.h"
#include "math.h"
#include "assert.h"
#include "stdlib.h"
#include "stdio.h"

const Vector2 centrePoint = {(float)WIDTH/2, (float)HEIGHT/2};

// --- VECTORS ---
float module (Vector2 v) {
  return sqrt(v.x * v.x + v.y * v.y);
}

void normalizeVec (Vector2 *v) {
  float mod = module(*v);
  v->x = v->x / mod;
  v->y = v->y / mod;
}

// --- Ball ---
void moveBall (Ball* ball, int mult) {
  assert(module(ball->orientation)<=1); // compiletime error if not
  ball->pos.x += mult * SPEED * ball->orientation.x;
  ball->pos.y -= mult * SPEED * ball->orientation.y;
}

void wallBounce (State* state){
  if (state->ball.pos.y <= BALL_RADIUS || state->ball.pos.y >= HEIGHT-BALL_RADIUS)
    state->ball.orientation.y *= -1;

  if (state->ball.pos.x <= BALL_RADIUS) state->mode = Dead;
  else if (state->ball.pos.x >= WIDTH-BALL_RADIUS) state->mode = Dead;
  return;
}

// --- Paddle ---
Rectangle buildRec (Vector2 pos, Vector2 size) {
  Rectangle result = {pos.x, pos.y, size.x, size.y};
  return result;
}

Rectangle buildPlayer (LeftRight side) {
  Rectangle result = (Rectangle){PLAYER_WIDTH, (float)PLAYER_POS_Y, PLAYER_WIDTH, PLAYER_HEIGHT};
  if (side == Right) result.x = WIDTH- PLAYER_WIDTH;
  return result;
}

void DrawPlayer(Rectangle rec, Color color) {
  DrawRectangleV((Vector2){rec.x, rec.y}, (Vector2){rec.width, rec.height}, color);
}

void paddleBounce (State *state) {
  // TODO implement if it touches the top of the paddle
  if (CheckCollisionCircleRec(state->ball.pos, state->ball.radius, state->player) || CheckCollisionCircleRec(state->ball.pos, state->ball.radius, state->enemy)) {
    state->ball.orientation.x *= -1;
    state->bounces += 1;
  }
}

void snapPaddle(Rectangle* paddle) {
  if (paddle->y < 0) paddle->y = 0;
  else if (paddle->y > HEIGHT - paddle->height) paddle->y = HEIGHT - paddle->height;
}

// --- Other ---
void centreText(char* str, int fontSize, Color txtColor) {
    int textRadius = MeasureText(str, fontSize) / 2;
    DrawText(str, centrePoint.x - textRadius, centrePoint.y, fontSize, txtColor);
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

void setLiveState(State* state) {
  Vector2 ballOrientation = {randomFloat(), randomFloat() };
  normalizeVec(&ballOrientation);
  Ball ball = (Ball){centrePoint, ballOrientation, BALL_RADIUS};

  *state = (State){0, Live, ball, buildPlayer(Left), buildPlayer(Right), 0, 0, 0};
}

void printState(State s) {
  printf("Bounces: %u\n", s.bounces);
  printf("Mode (integer form): %i\n", s.mode);
  printf("Ball not printed\n");
  printf("Player not printed\n");
  printf("Enemy not printed\n");
  printf("Countdown value: %i\n", s.countdownValue);
  printf("Countdown start: %du\n", s.countdownStart);
  printf("Connected players: %i\n", s.connected);
}
