#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_9828195426201177678)(void *);

void kernel_host_9828195426201177678(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_9828195426201177678, oa);
  CRTS_athread_join();
}
