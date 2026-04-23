#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_8607595517187487955)(void *);

void kernel_host_8607595517187487955(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_8607595517187487955, oa);
  CRTS_athread_join();
}
