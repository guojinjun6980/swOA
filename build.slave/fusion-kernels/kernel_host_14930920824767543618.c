#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_14930920824767543618)(void *);

void kernel_host_14930920824767543618(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_14930920824767543618, oa);
  CRTS_athread_join();
}
