#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_1513189204643337441)(void *);

void kernel_host_1513189204643337441(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_1513189204643337441, oa);
  CRTS_athread_join();
}
