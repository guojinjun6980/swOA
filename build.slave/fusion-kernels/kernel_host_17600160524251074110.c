#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_17600160524251074110)(void *);

void kernel_host_17600160524251074110(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_17600160524251074110, oa);
  CRTS_athread_join();
}
