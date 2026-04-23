#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5354701768032446803)(void *);

void kernel_host_5354701768032446803(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5354701768032446803, oa);
  CRTS_athread_join();
}
