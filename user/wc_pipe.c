#include "kernel/types.h"
#include "user/user.h"

int main(void) {
  int p[2];
  pipe(p);
  if (fork() == 0) {
    close(0);
    dup(p[0]);
    close(p[0]);
    close(p[1]);
    exec("wc", (char *[]){"wc", 0});
  } else {
    close(p[0]);
    write(p[1], "hello world\n", 12);
    close(p[1]);
    while (wait((int *)0) != -1) {
    };
  }
  return 0;
}
