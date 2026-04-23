#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_3362328253860953284)(void *);

void kernel_host_3362328253860953284(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_3362328253860953284, oa);
  CRTS_athread_join();
}
