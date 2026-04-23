#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_4181240233776583252)(void *);

void kernel_host_4181240233776583252(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_4181240233776583252, oa);
  CRTS_athread_join();
}
