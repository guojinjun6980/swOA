#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_10484618917739937341)(void *);

void kernel_host_10484618917739937341(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_10484618917739937341, oa);
  CRTS_athread_join();
}
