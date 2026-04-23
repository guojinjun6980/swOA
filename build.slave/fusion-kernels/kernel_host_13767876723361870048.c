#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_13767876723361870048)(void *);

void kernel_host_13767876723361870048(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_13767876723361870048, oa);
  CRTS_athread_join();
}
