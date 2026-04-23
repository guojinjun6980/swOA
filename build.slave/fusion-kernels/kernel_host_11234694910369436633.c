#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11234694910369436633)(void *);

void kernel_host_11234694910369436633(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11234694910369436633, oa);
  CRTS_athread_join();
}
