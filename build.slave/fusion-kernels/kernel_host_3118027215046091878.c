#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_3118027215046091878)(void *);

void kernel_host_3118027215046091878(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_3118027215046091878, oa);
  CRTS_athread_join();
}
