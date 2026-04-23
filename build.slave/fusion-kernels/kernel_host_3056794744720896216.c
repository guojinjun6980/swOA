#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_3056794744720896216)(void *);

void kernel_host_3056794744720896216(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_3056794744720896216, oa);
  CRTS_athread_join();
}
