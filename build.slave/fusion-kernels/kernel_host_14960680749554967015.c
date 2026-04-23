#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_14960680749554967015)(void *);

void kernel_host_14960680749554967015(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_14960680749554967015, oa);
  CRTS_athread_join();
}
