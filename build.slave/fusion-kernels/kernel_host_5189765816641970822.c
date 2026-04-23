#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_5189765816641970822)(void *);

void kernel_host_5189765816641970822(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_5189765816641970822, oa);
  CRTS_athread_join();
}
