#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_10653094078730851825)(void *);

void kernel_host_10653094078730851825(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_10653094078730851825, oa);
  CRTS_athread_join();
}
