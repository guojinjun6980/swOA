#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_13295163278675989947)(void *);

void kernel_host_13295163278675989947(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_13295163278675989947, oa);
  CRTS_athread_join();
}
