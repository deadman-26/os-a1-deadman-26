#include "kernel/types.h"
#include "kernel/sysinfo.h"
#include "user/user.h"

int
main(void)
{
  struct sysinfo before, after;
  int fd[2];

  if (sysinfo(&before) != 0) {
    printf("FAIL: sysinfo\n");
    exit(1);
  }

  printf("Free memory: %lu\n", before.freemem);
  printf("Processes: %lu\n", before.nproc);
  printf("Open files: %lu\n", before.nopenfile);

  if (pipe(fd) < 0) {
    printf("FAIL: pipe\n");
    exit(1);
  }

  if (sysinfo(&after) != 0 ||
      after.nopenfile != before.nopenfile + 2) {
    printf("FAIL: open file count\n");
    exit(1);
  }

  close(fd[0]);
  close(fd[1]);

  if (sysinfo(&after) != 0 ||
      after.nopenfile != before.nopenfile) {
    printf("FAIL: close file count\n");
    exit(1);
  }

  if (sysinfo((struct sysinfo *)-1) != -1) {
    printf("FAIL: invalid pointer\n");
    exit(1);
  }

  printf("PASS: basic sysinfo tests\n");
  exit(0);
}
