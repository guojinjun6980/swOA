#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_12208922653790633934)(void *);

void kernel_host_12208922653790633934(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_12208922653790633934, oa);
  CRTS_athread_join();
}
