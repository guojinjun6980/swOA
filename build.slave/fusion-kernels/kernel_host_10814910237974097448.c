#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_10814910237974097448)(void *);

void kernel_host_10814910237974097448(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_10814910237974097448, oa);
  CRTS_athread_join();
}
