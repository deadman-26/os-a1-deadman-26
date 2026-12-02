#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"
int main(int argc,char **argv) {
  if(argc < 3) goto bad;
  for(char *s=argv[1];*s;s++) if(*s<'0'||*s>'9') goto bad;
  if(trace(atoi(argv[1])) < 0) exit(1);
  exec(argv[2],argv+2);
  fprintf(2,"trace: exec failed\n"); exit(1);
bad:
  fprintf(2,"usage: trace <mask> <cmd> [args...]\n"); exit(1);
}
