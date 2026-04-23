#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_4089695605558063454)(void *);

void kernel_host_4089695605558063454(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_4089695605558063454, oa);
  CRTS_athread_join();
}
