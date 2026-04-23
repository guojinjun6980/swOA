#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5579468312897313468)(void *);

void kernel_host_5579468312897313468(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5579468312897313468, oa);
  CRTS_athread_join();
}
