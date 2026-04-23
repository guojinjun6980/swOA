#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_436083742221223941)(void *);

void kernel_host_436083742221223941(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_436083742221223941, oa);
  CRTS_athread_join();
}
