#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_4743308024924413732)(void *);

void kernel_host_4743308024924413732(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_4743308024924413732, oa);
  CRTS_athread_join();
}
