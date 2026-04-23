#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_16474014825694923176)(void *);

void kernel_host_16474014825694923176(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_16474014825694923176, oa);
  CRTS_athread_join();
}
