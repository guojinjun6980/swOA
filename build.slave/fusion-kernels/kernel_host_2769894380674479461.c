#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_2769894380674479461)(void *);

void kernel_host_2769894380674479461(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_2769894380674479461, oa);
  CRTS_athread_join();
}
