#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_1711344829487799974)(void *);

void kernel_host_1711344829487799974(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_1711344829487799974, oa);
  CRTS_athread_join();
}
