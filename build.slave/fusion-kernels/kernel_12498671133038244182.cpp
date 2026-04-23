//Feature-sw_code:S2A1102*A1102*
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_12498671133038244182(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_12498671133038244182(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_12498671133038244182(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif
