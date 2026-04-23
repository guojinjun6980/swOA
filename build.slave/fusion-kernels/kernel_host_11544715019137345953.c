#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11544715019137345953)(void *);

void kernel_host_11544715019137345953(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11544715019137345953, oa);
  CRTS_athread_join();
}
