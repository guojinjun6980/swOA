#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_18194556031340472576)(void *);

void kernel_host_18194556031340472576(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_18194556031340472576, oa);
  CRTS_athread_join();
}
