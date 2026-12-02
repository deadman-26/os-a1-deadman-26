#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"
static int match(char *p, char *s) {
  if(*p == '*') return match(p+1,s) || (*s && match(p,s+1));
  if(!*p) return !*s;
  return *s && *p == *s && match(p+1,s+1);
}
static void walk(char *dir, char *pat, int filter) {
  int fd = open(dir, O_RDONLY);
  if(fd < 0) { fprintf(2,"find: cannot open %s\n",dir); exit(1); }
  struct stat st;
  if(fstat(fd,&st) < 0 || st.type != T_DIR) { close(fd); return; }
  struct dirent de;
  while(read(fd,&de,sizeof(de)) == sizeof(de)) {
    if(!de.inum) continue;
    char name[DIRSIZ+1];
    memmove(name,de.name,DIRSIZ); name[DIRSIZ]=0;
    if(!strcmp(name,".") || !strcmp(name,"..")) continue;
    char path[512];
    int len = strlen(dir), nl = strlen(name);
    if(len + nl + 2 > sizeof(path)) continue;
    strcpy(path,dir);
    if(len && dir[len-1] != '/') { path[len++]='/'; path[len]=0; }
    strcpy(path+len,name);
    struct stat child;
    if(stat(path,&child) < 0) continue;
    if(match(pat,name) && (filter == 0 || (filter == 1 &&
        (child.type == T_FILE || child.type == T_DEVICE)) ||
        (filter == 2 && child.type == T_DIR))) printf("%s\n",path);
    if(child.type == T_DIR) walk(path,pat,filter);
  }
  close(fd);
}
int main(int argc,char **argv) {
  int type = 0;
  if(argc == 5 && !strcmp(argv[3],"-type")) {
    if(!strcmp(argv[4],"f")) type=1;
    else if(!strcmp(argv[4],"d")) type=2;
    else goto bad;
  } else if(argc != 3) goto bad;
  walk(argv[1],argv[2],type);
  exit(0);
bad:
  fprintf(2,"usage: find <dir> <pattern> [-type f|d]\n"); exit(1);
}
