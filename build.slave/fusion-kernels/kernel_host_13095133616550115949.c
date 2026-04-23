#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_13095133616550115949)(void *);

void kernel_host_13095133616550115949(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_13095133616550115949, oa);
  CRTS_athread_join();
}
