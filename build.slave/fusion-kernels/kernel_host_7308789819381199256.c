#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_7308789819381199256)(void *);

void kernel_host_7308789819381199256(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_7308789819381199256, oa);
  CRTS_athread_join();
}
