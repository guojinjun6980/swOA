#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_10497226412570990612)(void *);

void kernel_host_10497226412570990612(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_10497226412570990612, oa);
  CRTS_athread_join();
}
