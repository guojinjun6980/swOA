#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_4564638645995396212)(void *);

void kernel_host_4564638645995396212(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_4564638645995396212, oa);
  CRTS_athread_join();
}
