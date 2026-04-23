#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5533158023277854198)(void *);

void kernel_host_5533158023277854198(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5533158023277854198, oa);
  CRTS_athread_join();
}
