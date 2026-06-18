#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

int 
main(int argc, char *argv[]) 
{
  char *path = argv[1];
  char *target = argv[2];

  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  // strategy:
  // basic 
  // open loc and get children
  // if child = file && child = target, print it out
  // otherwise if child = dir, recurse on child

  // get fd for path
  if((fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return 1;
  }

  // get stat for fd
  if(fstat(fd, &st) < 0){
    fprintf(2, "ls: cannot stat %s\n", path);
    close(fd);
    return 1;
  }

  switch(st.type) {
    case T_DEVICE:
    case T_FILE:
      for(p=path+strlen(path); p >= path && *p != '/'; p--)
        ;
      p++;
      if(strcmp(p, target) == 0) {
          fprintf(1, "%s\n", path);
      }
      break;
    case T_DIR:
      // we know its a dir
      // recurse  on its children
      if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
        fprintf(1, "ls: path too long\n");
        break;
      }
      strcpy(buf, path);
      p = buf+strlen(buf);
      *p++ = '/'; // overwrites 0
      while(read(fd, &de, sizeof(de)) == sizeof(de)){
        if(de.inum == 0) {
          continue;
        }
        if (strcmp(de.name, ".") == 0)
          continue;
        if (strcmp(de.name, "..") == 0)
          continue;
        memmove(p, de.name, DIRSIZ);
        p[DIRSIZ] = 0;
        main(argc, (char *[]){argv[0], buf, argv[2]});
      }
    default:
      break;
  }
  close(fd);

  return 0;
}
