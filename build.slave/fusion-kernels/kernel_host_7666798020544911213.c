#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_7666798020544911213)(void *);

void kernel_host_7666798020544911213(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_7666798020544911213, oa);
  CRTS_athread_join();
}
