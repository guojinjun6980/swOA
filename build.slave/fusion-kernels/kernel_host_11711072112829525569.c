#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11711072112829525569)(void *);

void kernel_host_11711072112829525569(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11711072112829525569, oa);
  CRTS_athread_join();
}
