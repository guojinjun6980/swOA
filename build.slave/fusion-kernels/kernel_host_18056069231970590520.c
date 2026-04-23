#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_18056069231970590520)(void *);

void kernel_host_18056069231970590520(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_18056069231970590520, oa);
  CRTS_athread_join();
}
