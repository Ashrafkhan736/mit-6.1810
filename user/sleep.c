#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "user/user.h"
int main(int argc, char *argv[]) {
  if (argc <= 1) {
    printf("provide number of ticks\n");
    exit(1);
  }
  int tick_count = atoi(argv[1]);
  pause(tick_count);
  exit(0);
}
