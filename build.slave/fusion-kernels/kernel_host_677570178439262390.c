#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_677570178439262390)(void *);

void kernel_host_677570178439262390(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_677570178439262390, oa);
  CRTS_athread_join();
}
