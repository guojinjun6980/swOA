#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_2084384934046831942)(void *);

void kernel_host_2084384934046831942(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_2084384934046831942, oa);
  CRTS_athread_join();
}
