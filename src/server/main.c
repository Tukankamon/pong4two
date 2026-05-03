#include "../shared/utils.h"
#include "stdio.h"
#include "stdint.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {

  int sd = socket(PF_INET, SOCK_DGRAM, 0);
  if(sd < 0){
    printf("Error in socket");
    return 1;
  }

  uint16_t port = htons(PORT); // htons is byteswap
  struct sockaddr_in link = {0};
  link.sin_family = AF_INET;
  link.sin_port = port;
  link.sin_addr.s_addr = inet_addr(SERVER_IP);

  int result = bind(sd, (struct sockaddr *)&link, sizeof(link));
  if (result < 0) {
    printf("Error in binding");
    return 1;
  }

  printf("Listening...\n");
  State out; // Where data is saved
  struct sockaddr_in client_addr;
  socklen_t addr_len = sizeof(client_addr);
  ssize_t read = recvfrom(sd, &out, sizeof(out), 0, (struct sockaddr *)&client_addr, &addr_len);
  if (read < 0) {
    printf("Error reading recvfrom");
    return 1;
  }

  printState(out);
  close(sd);
  return 0;
}
