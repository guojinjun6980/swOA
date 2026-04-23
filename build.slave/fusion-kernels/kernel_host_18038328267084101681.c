#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_18038328267084101681)(void *);

void kernel_host_18038328267084101681(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_18038328267084101681, oa);
  CRTS_athread_join();
}
