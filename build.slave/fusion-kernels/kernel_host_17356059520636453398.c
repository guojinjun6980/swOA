#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_17356059520636453398)(void *);

void kernel_host_17356059520636453398(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_17356059520636453398, oa);
  CRTS_athread_join();
}
