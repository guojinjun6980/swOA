#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_14516561621248944045)(void *);

void kernel_host_14516561621248944045(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_14516561621248944045, oa);
  CRTS_athread_join();
}
