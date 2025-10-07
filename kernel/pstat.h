#ifndef _PSTAT_H_
#define _PSTAT_H_

#include "types.h" // brings in 'uint' definition

struct rusage {
  uint cputime;   // total CPU ticks
};

#endif