#include "kernel/types.h"
#include "user/user.h"

struct rusage {
  uint cputime;
};

int
main(void)
{
  int pid = fork();
  if (pid == 0) {
    // child does some simple work to use CPU time
    int x = 0;
    for (int i = 0; i < 5000000; i++)
      x += i;
    exit(0);
  }

  int status = 0;
  struct rusage ru;
  int child = wait2(&status, &ru);

  printf("child %d exited with status %d, cpu time: %d ticks\n",
         child, status, ru.cputime);

  exit(0);
}