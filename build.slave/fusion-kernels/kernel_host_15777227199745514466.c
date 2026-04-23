#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_15777227199745514466)(void *);

void kernel_host_15777227199745514466(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_15777227199745514466, oa);
  CRTS_athread_join();
}
