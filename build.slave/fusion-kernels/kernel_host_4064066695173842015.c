#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_4064066695173842015)(void *);

void kernel_host_4064066695173842015(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_4064066695173842015, oa);
  CRTS_athread_join();
}
