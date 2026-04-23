#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_17876976960434219323)(void *);

void kernel_host_17876976960434219323(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_17876976960434219323, oa);
  CRTS_athread_join();
}
