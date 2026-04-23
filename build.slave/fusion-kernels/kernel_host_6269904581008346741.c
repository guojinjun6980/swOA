#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_6269904581008346741)(void *);

void kernel_host_6269904581008346741(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_6269904581008346741, oa);
  CRTS_athread_join();
}
