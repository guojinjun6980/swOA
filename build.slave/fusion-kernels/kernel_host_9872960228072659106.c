#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_9872960228072659106)(void *);

void kernel_host_9872960228072659106(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_9872960228072659106, oa);
  CRTS_athread_join();
}
