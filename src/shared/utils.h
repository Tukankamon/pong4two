#include "raylib.h"

#define PORT (6060)
#define SERVER_IP ("127.0.0.1")

#define WIDTH (500)
#define HEIGHT (100)
#define SPEED (10.0f)
#define BG_COLOR (RAYWHITE)
#define TEXT_COLOR (LIGHTGRAY)
#define FONT_SIZE (20)
#define BALL_RADIUS (10)
#define COUNTDOWN_TIME (3)

#define PLAYER_COLOR (MAROON)
#define PLAYER_WIDTH (20)
#define PLAYER_HEIGHT (60)
#define PLAYER_POS_Y (HEIGHT/2- PLAYER_HEIGHT/2)

extern const Vector2 centrePoint;

typedef enum { Left, Right} LeftRight;

typedef enum { Start, Live, Dead} Mode;

typedef struct {
  Vector2 pos;
  Vector2 orientation;
  int radius;
} Ball;

typedef struct {
  unsigned bounces;
  Mode mode;
  Ball ball;
  Rectangle player;
  Rectangle enemy;
  int countdownValue;
  double countdownStart;
  int connected; // number of connected players
} State;

float module (Vector2 v);
void normalizeVec (Vector2 *v);

void moveBall (Ball* ball, int mult);
void wallBounce (State* state);

Rectangle buildRec (Vector2 pos, Vector2 size);
Rectangle buildPlayer (LeftRight side);
void DrawPlayer (Rectangle rec, Color color);
void paddleBounce (State *state);
void snapPaddle(Rectangle* paddle);

void centreText(char* str, int fontSize, Color txtColor);
float randomFloat();
void setLiveState(State* state);
void printState(State state);
