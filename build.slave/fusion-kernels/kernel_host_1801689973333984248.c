#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_1801689973333984248)(void *);

void kernel_host_1801689973333984248(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_1801689973333984248, oa);
  CRTS_athread_join();
}
