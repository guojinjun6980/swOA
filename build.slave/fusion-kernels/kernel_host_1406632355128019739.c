#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_1406632355128019739)(void *);

void kernel_host_1406632355128019739(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_1406632355128019739, oa);
  CRTS_athread_join();
}
