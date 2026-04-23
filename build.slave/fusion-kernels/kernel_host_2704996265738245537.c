#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_2704996265738245537)(void *);

void kernel_host_2704996265738245537(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_2704996265738245537, oa);
  CRTS_athread_join();
}
