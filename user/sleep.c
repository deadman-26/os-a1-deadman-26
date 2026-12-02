#include "kernel/types.h"
#include "user/user.h"
int main(int argc, char **argv) {
  if(argc != 2 || !argv[1][0]) goto bad;
  int n = 0;
  for(char *s = argv[1]; *s; s++) {
    if(*s < '0' || *s > '9' || n > (2147483647 - (*s - '0')) / 10) goto bad;
    n = n * 10 + (*s - '0');
  }
  if(pause(n) < 0) exit(1);
  exit(0);
bad:
  fprintf(2, "usage: sleep <ticks>\n");
  exit(1);
}
