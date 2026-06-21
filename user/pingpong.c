#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  int childPipe[2], parentPipe[2];
  char byte = '1';
  pipe(childPipe);
  pipe(parentPipe);
  char buf[1];
  if (fork() == 0) {
    // close parentPipe read and childPipe write
    close(parentPipe[0]);
    close(childPipe[1]);
    // read on childPipe
    int pid = getpid();
    if (read(childPipe[0], buf, 1) > 0) {
      printf("%d: received ping\n", pid);
    }
    close(childPipe[0]);
    // write to parentPipe pong
    write(parentPipe[1], &byte, 1);
    close(parentPipe[1]);
  } else {
    close(parentPipe[1]);
    close(childPipe[0]);
    // write to child ping
    write(childPipe[1], &byte, 1);
    close(childPipe[1]);
    // read on parentPipe pong
    int pid = getpid();
    if (read(parentPipe[0], buf, 1) > 0) {
      printf("%d: received pong\n", pid);
    }
    close(parentPipe[0]);
    wait(0);
  }
  exit(0);

  return 0;
}
