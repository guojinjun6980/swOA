#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5285627496081891117)(void *);

void kernel_host_5285627496081891117(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5285627496081891117, oa);
  CRTS_athread_join();
}
