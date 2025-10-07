#include "kernel/types.h"
#include "user/user.h"

struct rusage {
  uint cputime;
};

int
main(int argc, char *argv[])
{
  if (argc < 2) {
    fprintf(2, "usage: time command [args...]\n");
    exit(1);
  }

  uint start = uptime();

  int pid = fork();
  if (pid < 0) {
    fprintf(2, "time: fork failed\n");
    exit(1);
  }

  if (pid == 0) {
    exec(argv[1], &argv[1]);
    fprintf(2, "time: exec %s failed\n", argv[1]);
    exit(1);
  }

  int status = 0;
  struct rusage ru;
  wait2(&status, &ru);

  uint end = uptime();
  uint elapsed = end - start;
  uint cpu = ru.cputime;
  uint percent = elapsed ? (cpu * 100) / elapsed : 0;

  printf("elapsed: %d ticks, cpu: %d ticks, %d%% cpu\n",
         elapsed, cpu, percent);

  exit(0);
}