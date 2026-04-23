#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_18110621675970109649)(void *);

void kernel_host_18110621675970109649(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_18110621675970109649, oa);
  CRTS_athread_join();
}
