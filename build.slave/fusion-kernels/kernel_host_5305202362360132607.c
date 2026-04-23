#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5305202362360132607)(void *);

void kernel_host_5305202362360132607(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5305202362360132607, oa);
  CRTS_athread_join();
}
