#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_13787752801772713226)(void *);

void kernel_host_13787752801772713226(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_13787752801772713226, oa);
  CRTS_athread_join();
}
