#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_14772865060589351907)(void *);

void kernel_host_14772865060589351907(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_14772865060589351907, oa);
  CRTS_athread_join();
}
