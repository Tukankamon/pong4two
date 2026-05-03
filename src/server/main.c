#include "../shared/utils.h"
#include "stdio.h"
#include "stdint.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

struct sockaddr_in players[2];
int connected = 0;

int find_or_register(struct sockaddr_in *addr) {
    for (int i = 0; i < connected; i++) {
      // Check if the palyer is already registered
      if (players[i].sin_addr.s_addr == addr->sin_addr.s_addr &&
          players[i].sin_port == addr->sin_port)
          return i; // 0 = player1, 1 = player2
    }
    if (connected < 2) {
        players[connected] = *addr;
        return connected++;
    }
    return -1; // server full
}

int main() {
  int sd = socket(PF_INET, SOCK_DGRAM, 0);
  if(sd < 0){
    printf("Error in socket");
    return 1;
  }

  uint16_t port = htons(PORT); // htons is byteswap
  struct sockaddr_in link = {AF_INET, port, inet_addr(SERVER_IP)};

  int result = bind(sd, (struct sockaddr *)&link, sizeof(link));
  if (result < 0) {
    printf("Error in binding");
    return 1;
  }

  printf("Listening...\n");
  State state; // Where data is saved
  struct sockaddr_in client_addr;
  socklen_t addr_len = sizeof(client_addr);

  ssize_t read = 0;
  while (read >= 0) {
    read = recvfrom(sd, &state, sizeof(state), 0, (struct sockaddr *)&client_addr, &addr_len);
    printState(state);
    int player = find_or_register(&client_addr);
    if (player < 0) continue; // ignore unknown clients once full
    printf("packet from player %d\n", player + 1);

    // Send back state
    state.connected = connected;
    if (connected == 2) {
      for (int i = 0; i < state.connected; i++) {
        sendto(sd, &state, sizeof(state), 0, (struct sockaddr *)&players[i], sizeof(players[i]));
        printf("Sent state to player %i\n", i);
      }
    }
  }

  if (read < 0) {
    printf("Error reading recvfrom");
    return 1;
  }

  close(sd);
  return 0;
}
