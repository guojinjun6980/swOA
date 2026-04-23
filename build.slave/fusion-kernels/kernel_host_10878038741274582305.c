#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_10878038741274582305)(void *);

void kernel_host_10878038741274582305(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_10878038741274582305, oa);
  CRTS_athread_join();
}
