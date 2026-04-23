#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11078693922887474255)(void *);

void kernel_host_11078693922887474255(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11078693922887474255, oa);
  CRTS_athread_join();
}
