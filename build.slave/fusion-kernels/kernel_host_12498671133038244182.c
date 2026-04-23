#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_12498671133038244182)(void *);

void kernel_host_12498671133038244182(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_12498671133038244182, oa);
  CRTS_athread_join();
}
