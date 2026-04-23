#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5425075240490291438)(void *);

void kernel_host_5425075240490291438(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5425075240490291438, oa);
  CRTS_athread_join();
}
