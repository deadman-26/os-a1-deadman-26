#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/uproc.h"
#include "user/user.h"
static char *states[] = {"unused","used","sleeping","runnable","running","zombie"};
int main(void) {
  struct uproc entries[NPROC];
  int n=getprocs(entries,NPROC);
  if(n<0) { fprintf(2,"ps: getprocs failed\n"); exit(1); }
  printf("PID\tPPID\tSTATE\tSIZE\tNAME\n");
  for(int i=0;i<n;i++) {
    int state=entries[i].state;
    printf("%d\t%d\t%s\t%lu\t%s\n",entries[i].pid,entries[i].ppid,
      state>=0 && state<6 ? states[state] : "unknown",entries[i].sz,entries[i].name);
  }
  exit(0);
}
