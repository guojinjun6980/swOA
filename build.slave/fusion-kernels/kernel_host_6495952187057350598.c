#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_6495952187057350598)(void *);

void kernel_host_6495952187057350598(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_6495952187057350598, oa);
  CRTS_athread_join();
}
