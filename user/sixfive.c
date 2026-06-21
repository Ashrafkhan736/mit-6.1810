#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "user/user.h"

char buf[1];
void sixfive(int fd) {
  int n, token_count = 0;
  char token[1024];

  while ((n = read(fd, buf, sizeof(buf))) > 0) {
    if (strchr(" -\r\t\n./,", buf[0])) {
      token[token_count] = '\0';
      int num = atoi(token);
      if (num % 5 == 0 || num % 6 == 0) {
        printf("%d\n", num);
      }
      token_count = 0;
    } else {
      token[token_count] = buf[0];
      token_count++;
    }
  }

  if (token_count > 0) {

    token[token_count] = '\0';
    int num = atoi(token);
    if (num % 5 == 0 || num % 6 == 0) {
      printf("%d\n", num);
    }
  }

  if (n < 0) {
    fprintf(2, "sixfive: read error\n");
    exit(1);
  }
}

int main(int argc, char *argv[]) {
  int fd, i;
  if (argc <= 1) {
    printf("sixfive: provide filename\n");
    exit(1);
  }

  for (i = 1; i < argc; i++) {
    printf("sixfive: opening file %s\n", argv[i]);
    if ((fd = open(argv[i], O_RDONLY)) < 0) {
      fprintf(2, "sixfive: cannot open %s\n", argv[i]);
      exit(1);
    }
    sixfive(fd);
    close(fd);
  }
  exit(0);
}
