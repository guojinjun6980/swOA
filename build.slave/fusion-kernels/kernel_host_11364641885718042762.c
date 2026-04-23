#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11364641885718042762)(void *);

void kernel_host_11364641885718042762(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11364641885718042762, oa);
  CRTS_athread_join();
}
