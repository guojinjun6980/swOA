#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_13029536952378754949)(void *);

void kernel_host_13029536952378754949(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_13029536952378754949, oa);
  CRTS_athread_join();
}
