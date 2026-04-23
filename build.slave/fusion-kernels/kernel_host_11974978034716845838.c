#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11974978034716845838)(void *);

void kernel_host_11974978034716845838(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11974978034716845838, oa);
  CRTS_athread_join();
}
