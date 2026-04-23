#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5341804159594033185)(void *);

void kernel_host_5341804159594033185(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5341804159594033185, oa);
  CRTS_athread_join();
}
