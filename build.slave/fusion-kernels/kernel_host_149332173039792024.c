#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_149332173039792024)(void *);

void kernel_host_149332173039792024(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_149332173039792024, oa);
  CRTS_athread_join();
}
