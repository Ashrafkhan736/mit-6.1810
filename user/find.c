#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "kernel/stat.h"
#include "kernel/types.h"
#include "user/user.h"

int is_filename_match(char *path, char *file_name) {
  char *base_file_name = path + strlen(path);
  while (base_file_name >= path && *base_file_name != '/') {
    base_file_name--;
  }
  base_file_name++;
  if (strcmp(base_file_name, file_name) == 0) {
    return 1;
  }
  return 0;
}

int find(char *path, char *target_name) {
  int fd;
  char buf[512];
  struct stat st;
  struct dirent de;
  // get file decriptor on the path
  if ((fd = open(path, O_RDONLY)) < 0) {
    fprintf(2, "find: failed to open %s\n", path);
    exit(1);
  }
  // get the stat of fd
  if (fstat(fd, &st) < 0) {
    fprintf(2, "find: failed to stat %s\n", path);
    exit(1);
  }

  switch (st.type) {
  case T_DEVICE:
  case T_FILE:
    if (is_filename_match(path, target_name) == 1) {
      printf("%s\n", path);
    }
    break;
  case T_DIR:
    strcpy(buf, path);
    char *p = buf + strlen(buf);
    *p++ = '/';
    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
      if (de.inum == 0)
        continue;
      if (strcmp(de.name, ".") != 0 && strcmp(de.name, "..") != 0) {
        memmove(p, de.name, DIRSIZ);
        p[DIRSIZ] = 0;
        // printf("debug: reached file %s\n", buf);
        find(buf, target_name);
      }
    }
  }
  close(fd);
  return 0;
}

int main(int argc, char *argv[]) {
  // if the number of argc is less than or equqal to 1 the return
  if (argc != 3) {
    fprintf(2, "find: provide exactly one argument, provided %d\n", argc - 1);
    exit(1);
  }
  find(argv[1], argv[2]);
  return 0;
}
