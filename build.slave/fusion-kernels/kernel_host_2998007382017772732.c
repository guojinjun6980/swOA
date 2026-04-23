#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_2998007382017772732)(void *);

void kernel_host_2998007382017772732(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_2998007382017772732, oa);
  CRTS_athread_join();
}
