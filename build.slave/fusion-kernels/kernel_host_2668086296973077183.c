#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_2668086296973077183)(void *);

void kernel_host_2668086296973077183(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_2668086296973077183, oa);
  CRTS_athread_join();
}
