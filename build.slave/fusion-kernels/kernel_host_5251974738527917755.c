#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5251974738527917755)(void *);

void kernel_host_5251974738527917755(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5251974738527917755, oa);
  CRTS_athread_join();
}
