#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11734272273339620725)(void *);

void kernel_host_11734272273339620725(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11734272273339620725, oa);
  CRTS_athread_join();
}
