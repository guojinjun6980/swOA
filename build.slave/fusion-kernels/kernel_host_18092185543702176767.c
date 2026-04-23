#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_18092185543702176767)(void *);

void kernel_host_18092185543702176767(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_18092185543702176767, oa);
  CRTS_athread_join();
}
