#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_167483268786796797)(void *);

void kernel_host_167483268786796797(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_167483268786796797, oa);
  CRTS_athread_join();
}
