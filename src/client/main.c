#include "../shared/utils.h"

#include "raylib.h"
#include "stdio.h"

#include <unistd.h>
#include "time.h"
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

void updateState(State *local, int sd, struct sockaddr_in server_addr);

void whileAlive(State* state, int sd, struct sockaddr_in server_addr) {
  setLiveState(state);
  updateState(state, sd, server_addr);

  while(!WindowShouldClose() && state->mode == Live)
  {

    // Dont allow in mutliplayer
    if (state->connected < 2) {
      if (IsKeyDown(KEY_UP)) state->enemy.y -= SPEED;
      else if (IsKeyDown(KEY_DOWN)) state->enemy.y += SPEED;
    }

    // Controls are inverted for some reason
    if (IsKeyDown(KEY_W)) state->player.y -= SPEED;
    else if (IsKeyDown(KEY_S)) state->player.y += SPEED;

    if (IsKeyDown(KEY_K)) state->player.y -= SPEED;
    else if (IsKeyDown(KEY_J)) state->player.y += SPEED;

    snapPaddle(&state->player);
    snapPaddle(&state->enemy);
    
    moveBall(&state->ball, 1);
    wallBounce(state);
    paddleBounce(state);

    BeginDrawing();
    ClearBackground(BG_COLOR);
    char str[sizeof(state->bounces)];
    sprintf(str, "%u", state->bounces);
    centreText(str, 20, TEXT_COLOR);

    DrawPlayer(state->player, PLAYER_COLOR);
    DrawPlayer(state->enemy, PLAYER_COLOR);
    DrawCircleV(state->ball.pos, state->ball.radius, PLAYER_COLOR);

    EndDrawing();
  }
}

void whileDead(State* state, int sd, struct sockaddr_in server_addr) {
  while(!WindowShouldClose() && state->mode == Dead) {
    updateState(state, sd, server_addr);
    if (IsKeyPressed(KEY_SPACE)) setLiveState(state);
    BeginDrawing();
    ClearBackground(BG_COLOR);
    char str[50] = "DEAD! Press space to play again";
    centreText(str, FONT_SIZE, TEXT_COLOR);
    EndDrawing();
  }
}

void startMenu(State* state, int sd, struct sockaddr_in server_addr) {
  while(!WindowShouldClose() && state->mode == Start) {
    updateState(state, sd, server_addr);
    if (IsKeyPressed(KEY_SPACE) && state->countdownValue == 0){
      state->countdownValue = COUNTDOWN_TIME;
      state->countdownStart = GetTime();
    };

    BeginDrawing();
    ClearBackground(BG_COLOR);

    if (state->countdownValue > 0) {
      double elapsed = GetTime() - state->countdownStart;
      state->countdownValue = 3 - (int)elapsed;  // 3, 2, 1
      char num[2];
      sprintf(num, "%d", state->countdownValue);
      centreText(num, FONT_SIZE, TEXT_COLOR);
      if (elapsed >= 3.0) setLiveState(state);
    } else {
      char str[50] = "Press space to start playing";
      centreText(str, FONT_SIZE, TEXT_COLOR);
    }
    
    EndDrawing();
  }
}

void updateState(State* state, int sd, struct sockaddr_in server_addr) {
  ssize_t sent = sendto(sd, state, sizeof(*state), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (sent < 0) {
      printf("Error in sendto");
      return;
  }
  //printf("Sent %zd bytes to %s:%d\n", sent, SERVER_IP, PORT);

  socklen_t addr_len = sizeof(server_addr);
  ssize_t read = recvfrom(sd, state, sizeof(*state), 0, (struct sockaddr *)&server_addr, &addr_len);
  if (read < 0 && errno != EAGAIN) perror("recvfrom"); // Only when there is an actually error and not just empty

  return;
}

int main() {
  State state;
  setLiveState(&state); // To avoid garbage
  
  int sd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sd < 0) {
      printf("Error in socket");
      return 1;
  }
  // This should stop revcfrom from blocking when there are no messages
  int flags = fcntl(sd, F_GETFL, 0);
  fcntl(sd, F_SETFL, flags | O_NONBLOCK);

  struct sockaddr_in server_addr = {0};
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

  state.mode = Start;
  srand(time(NULL)); // Seeding random numbers

  InitWindow(WIDTH, HEIGHT, "pong");
  SetTargetFPS(60);

  while(!WindowShouldClose()) {
    switch (state.mode) {
      case Live: whileAlive(&state, sd, server_addr); break;
      case Dead: whileDead(&state, sd, server_addr); break;
      case Start: startMenu(&state, sd, server_addr); break;
    }
  }

  CloseWindow();
  close(sd);
  return 0;
}
