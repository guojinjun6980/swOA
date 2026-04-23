#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_17572185407420011884)(void *);

void kernel_host_17572185407420011884(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_17572185407420011884, oa);
  CRTS_athread_join();
}
