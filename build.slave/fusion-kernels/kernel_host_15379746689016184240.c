#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_15379746689016184240)(void *);

void kernel_host_15379746689016184240(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_15379746689016184240, oa);
  CRTS_athread_join();
}
