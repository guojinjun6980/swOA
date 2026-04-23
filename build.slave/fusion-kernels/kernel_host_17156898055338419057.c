#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_17156898055338419057)(void *);

void kernel_host_17156898055338419057(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_17156898055338419057, oa);
  CRTS_athread_join();
}
