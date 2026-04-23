#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_13670386984375334520)(void *);

void kernel_host_13670386984375334520(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_13670386984375334520, oa);
  CRTS_athread_join();
}
