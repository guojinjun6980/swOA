#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_8054816732667103883)(void *);

void kernel_host_8054816732667103883(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_8054816732667103883, oa);
  CRTS_athread_join();
}
