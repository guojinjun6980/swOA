#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_561946464185660303)(void *);

void kernel_host_561946464185660303(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_561946464185660303, oa);
  CRTS_athread_join();
}
