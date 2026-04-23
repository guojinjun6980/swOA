#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_3801595614667731380)(void *);

void kernel_host_3801595614667731380(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_3801595614667731380, oa);
  CRTS_athread_join();
}
