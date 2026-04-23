#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11180554648481108675)(void *);

void kernel_host_11180554648481108675(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11180554648481108675, oa);
  CRTS_athread_join();
}
