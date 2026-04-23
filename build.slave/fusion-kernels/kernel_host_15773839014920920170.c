#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_15773839014920920170)(void *);

void kernel_host_15773839014920920170(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_15773839014920920170, oa);
  CRTS_athread_join();
}
