#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_11898547265621422695)(void *);

void kernel_host_11898547265621422695(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_11898547265621422695, oa);
  CRTS_athread_join();
}
