#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_13054536613402403077)(void *);

void kernel_host_13054536613402403077(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_13054536613402403077, oa);
  CRTS_athread_join();
}
