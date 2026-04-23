#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_940921560178879518)(void *);

void kernel_host_940921560178879518(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_940921560178879518, oa);
  CRTS_athread_join();
}
