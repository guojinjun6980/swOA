#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_8777880335271097754)(void *);

void kernel_host_8777880335271097754(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_8777880335271097754, oa);
  CRTS_athread_join();
}
