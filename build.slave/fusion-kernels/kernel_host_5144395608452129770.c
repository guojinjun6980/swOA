#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5144395608452129770)(void *);

void kernel_host_5144395608452129770(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5144395608452129770, oa);
  CRTS_athread_join();
}
