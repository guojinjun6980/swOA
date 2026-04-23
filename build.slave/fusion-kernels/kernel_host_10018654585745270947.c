#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_10018654585745270947)(void *);

void kernel_host_10018654585745270947(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_10018654585745270947, oa);
  CRTS_athread_join();
}
