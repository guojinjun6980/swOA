#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11785900214035726808)(void *);

void kernel_host_11785900214035726808(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11785900214035726808, oa);
  CRTS_athread_join();
}
