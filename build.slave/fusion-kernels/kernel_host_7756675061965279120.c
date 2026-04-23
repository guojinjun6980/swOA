#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_7756675061965279120)(void *);

void kernel_host_7756675061965279120(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_7756675061965279120, oa);
  CRTS_athread_join();
}
