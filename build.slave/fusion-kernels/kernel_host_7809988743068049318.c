#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_7809988743068049318)(void *);

void kernel_host_7809988743068049318(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_7809988743068049318, oa);
  CRTS_athread_join();
}
