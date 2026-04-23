#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_16025009267156524296)(void *);

void kernel_host_16025009267156524296(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_16025009267156524296, oa);
  CRTS_athread_join();
}
