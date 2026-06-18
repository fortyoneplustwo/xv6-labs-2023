#include "kernel/param.h"
#include "kernel/types.h"
#include "user.h"

#define BUFSZ 512
#define NULL (void *)0

int main(int argc, char *argv[]) {
  int n;
  int i = 0;
  int len = 0;
  int bufsz = BUFSZ;

  // char *nil;
  // char *null = (char *)&nil;

  char *p;
  char *start = NULL;
  char *args[MAXARG];

  char *buf = (char *)malloc(bufsz);
  if (!buf)
    exit(1);
  buf[bufsz - 1] = 0;
  char *cursor = buf;

  while ((n = read(0, cursor, bufsz - len - 1)) > 0) {
    if (n == bufsz - len - 1) {
      char *doubled = (char *)malloc(bufsz * 2);
      memcpy(doubled, buf, bufsz);
      doubled[bufsz * 2 - 1] = 0;
      free(buf);
      buf = doubled;
      cursor = doubled + bufsz - 1;
      bufsz *= 2;
    }
    len += n;
    buf[len] = 0;
  }

  for (p = buf; p <= buf + len; p++) {
    switch (*p) {
    case 0:
      break;
    case ' ':
      if (!start) {
        break;
      }
      *p = 0;
      args[i++] = start;
      start = NULL;
      break;
    case '\n':
      if (start) {
        args[i++] = start;
        start = NULL;
      }
      *p = 0;
      i = 0;
      int pid = fork();
      if (pid == 0) {
        exec("xargs", args);
      } else {
        wait(&pid);
      }
      break;
    default:
      if (!start)
        start = p;
    }
  }

  return 0;
}
