#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_9476223794341086031)(void *);

void kernel_host_9476223794341086031(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_9476223794341086031, oa);
  CRTS_athread_join();
}
