#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_2904305052371605897)(void *);

void kernel_host_2904305052371605897(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_2904305052371605897, oa);
  CRTS_athread_join();
}
