#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_13527600874346049264)(void *);

void kernel_host_13527600874346049264(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_13527600874346049264, oa);
  CRTS_athread_join();
}
