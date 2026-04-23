#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5957403211722286006)(void *);

void kernel_host_5957403211722286006(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5957403211722286006, oa);
  CRTS_athread_join();
}
