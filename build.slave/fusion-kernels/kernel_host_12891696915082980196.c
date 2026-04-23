#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_12891696915082980196)(void *);

void kernel_host_12891696915082980196(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_12891696915082980196, oa);
  CRTS_athread_join();
}
