#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_12212767355619869273)(void *);

void kernel_host_12212767355619869273(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_12212767355619869273, oa);
  CRTS_athread_join();
}
