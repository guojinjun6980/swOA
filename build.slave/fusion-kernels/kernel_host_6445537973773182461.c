#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_6445537973773182461)(void *);

void kernel_host_6445537973773182461(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_6445537973773182461, oa);
  CRTS_athread_join();
}
