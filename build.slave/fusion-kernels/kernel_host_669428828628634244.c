#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_669428828628634244)(void *);

void kernel_host_669428828628634244(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_669428828628634244, oa);
  CRTS_athread_join();
}
