#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_17506849007025892946)(void *);

void kernel_host_17506849007025892946(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_17506849007025892946, oa);
  CRTS_athread_join();
}
