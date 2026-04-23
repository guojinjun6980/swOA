#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_16514618981259130990)(void *);

void kernel_host_16514618981259130990(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_16514618981259130990, oa);
  CRTS_athread_join();
}
