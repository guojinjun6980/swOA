#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_18070178787332596206)(void *);

void kernel_host_18070178787332596206(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_18070178787332596206, oa);
  CRTS_athread_join();
}
