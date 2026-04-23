#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_4906694738975844078)(void *);

void kernel_host_4906694738975844078(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_4906694738975844078, oa);
  CRTS_athread_join();
}
