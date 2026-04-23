#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_10227889028461526473)(void *);

void kernel_host_10227889028461526473(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_10227889028461526473, oa);
  CRTS_athread_join();
}
