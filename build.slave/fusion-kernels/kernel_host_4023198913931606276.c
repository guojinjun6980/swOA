#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_4023198913931606276)(void *);

void kernel_host_4023198913931606276(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_4023198913931606276, oa);
  CRTS_athread_join();
}
