#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_928901692857333394)(void *);

void kernel_host_928901692857333394(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_928901692857333394, oa);
  CRTS_athread_join();
}
