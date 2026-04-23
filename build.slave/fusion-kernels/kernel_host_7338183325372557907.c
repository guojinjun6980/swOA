#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_7338183325372557907)(void *);

void kernel_host_7338183325372557907(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_7338183325372557907, oa);
  CRTS_athread_join();
}
