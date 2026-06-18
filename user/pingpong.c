#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int p1[2];
  int p2[2];
  pipe(p1);
  pipe(p2);

  char byte = 'x';
  int n;
  char c;

  write(p1[1], (void *)&byte, sizeof(char));

  int pid = fork();
  if(pid == 0) {
    while(1) {
      n = read(p1[0], (void *)&c, 1);
      if (n == 1) {
        break;
      }
      if (n < 0) {
        fprintf(2, "read error\n");
        exit(1);
      }
    }
    close(p1[0]);
    close(p1[1]);

    fprintf(1, "%d: received ping\n", getpid());

    write(p2[1], (void*)&byte, 1);
    exit(0);
  } else {
    wait(&pid);

    while(1) {
      n = read(p2[0], (void *)&c, sizeof(char));
      // why doesn't it work with n == 0?
      if (n == 1) {
        break;
      }
      if (n == -1) {
        fprintf(2, "%d, read error\n", getpid());
        exit(1);
      }
    }
    close(p2[0]);
    close(p2[1]);

    fprintf(1, "%d: received pong\n", getpid());
    exit(0);
  }
}
