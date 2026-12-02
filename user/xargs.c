#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"
#define BUFSIZE 4096
static char words[BUFSIZE];
static char *args[MAXARG+1];
static int base, n, pos, failed;
static void run(void) {
  if(n == 0) return;
  args[base+n]=0;
  int pid=fork();
  if(pid < 0) { failed=1; return; }
  if(pid == 0) { exec(args[0],args); fprintf(2,"xargs: exec failed\n"); exit(1); }
  int status=0;
  if(wait(&status)<0 || status!=0) failed=1;
  n=0; pos=0;
}
static void pushword(int start) {
  args[base+n++]=words+start;
}
int main(int argc,char **argv) {
  int limit=MAXARG, idx=1, grouped=0;
  if(argc>1 && !strcmp(argv[1],"-n")) {
    if(argc<4 || !argv[2][0]) goto bad;
    limit=0;
    for(char *s=argv[2];*s;s++) {
      if(*s<'0'||*s>'9'||limit>100000) goto bad;
      limit=limit*10+*s-'0';
    }
    if(limit<1) goto bad;
    grouped=1; idx=3;
  }
  if(idx>=argc || argc-idx>MAXARG) goto bad;
  base=argc-idx;
  for(int i=0;i<base;i++) args[i]=argv[idx+i];
  if(limit>MAXARG-base) limit=MAXARG-base;
  if(limit<1) goto bad;
  int inword=0, start=0; char c;
  while(read(0,&c,1)==1) {
    int sep=(c==' '||c=='\t'||c=='\n');
    if(sep) {
      if(inword) { words[pos++]=0; pushword(start); inword=0; }
      if((grouped && n>=limit) || (!grouped && c=='\n')) run();
    } else {
      if(!inword) { if(n >= limit) run(); if(pos>=BUFSIZE-1) { fprintf(2,"xargs: input too long\n"); exit(1); } start=pos; inword=1; }
      if(pos>=BUFSIZE-1) { fprintf(2,"xargs: input too long\n"); exit(1); }
      words[pos++]=c;
    }
  }
  if(inword) { words[pos++]=0; pushword(start); }
  run(); exit(failed ? 1 : 0);
bad:
  fprintf(2,"usage: xargs [-n N] cmd [args...]\n"); exit(1);
}
