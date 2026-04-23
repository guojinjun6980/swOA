#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_10684813919188201429)(void *);

void kernel_host_10684813919188201429(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_10684813919188201429, oa);
  CRTS_athread_join();
}
