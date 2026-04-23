#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_12312923941396381076)(void *);

void kernel_host_12312923941396381076(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_12312923941396381076, oa);
  CRTS_athread_join();
}
