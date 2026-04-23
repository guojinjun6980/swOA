#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_3904638810941265799)(void *);

void kernel_host_3904638810941265799(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_3904638810941265799, oa);
  CRTS_athread_join();
}
