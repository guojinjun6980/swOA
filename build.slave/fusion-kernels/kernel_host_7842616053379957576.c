#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_7842616053379957576)(void *);

void kernel_host_7842616053379957576(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_7842616053379957576, oa);
  CRTS_athread_join();
}
